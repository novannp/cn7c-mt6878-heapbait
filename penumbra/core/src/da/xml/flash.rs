/*
    SPDX-License-Identifier: AGPL-3.0-or-later
    SPDX-FileCopyrightText: 2025-2026 Shomy
*/
use log::debug;
use memchr::memmem;

#[cfg(feature = "exploits")]
use crate::exploit::heapbait_flash;
use crate::activity::Activity;
use crate::da::protocol::SPARSE_TIMEOUT;
use crate::da::xml::structs::{PartitionChangedStatus, ProtectedRecord};
use crate::da::xml::{
    CMD_DOWNLOAD_FILE,
    CMD_END,
    CMD_FILE_SYSTEM_OP,
    CMD_PROGRESS_REPORT,
    CMD_UPLOAD_FILE,
    EraseFlash,
    ErasePartition,
    FileSystemOp,
    FlashUpdate,
    ReadFlash,
    ReadPartition,
    WriteFlash,
    WritePartition,
    XmlCmdLifetime,
};
use crate::da::{NOOP_PROGRESS, ScatterFile, Xml};
use crate::error::{PenumbraError, ProtocolError, XmlErrorKind};
use crate::port::{MAX_TIMEOUT, MtkPort};
use crate::storage::is_sparse;
use crate::traits::{
    FromBytes,
    Peekable,
    ProgressCallback,
    Reader,
    ReaderSource,
    Writer,
    WriterSink,
};
use crate::utils::xml::get_tag;
use crate::{DownloadProtocol, PartitionKind, Result, Storage};

pub fn read_flash<P, W, F>(
    xml: &mut Xml,
    port: &mut P,
    addr: u64,
    size: u64,
    section: PartitionKind,
    writer: W,
    progress: F,
) -> Result<()>
where
    P: MtkPort,
    W: Writer,
    F: ProgressCallback,
{
    debug!("Reading flash at address {:#X} with size {:#X}", addr, size);

    xmlcmd!(xml, port, ReadFlash, section, section, size, addr)?;
    xml.upload_data(port, size, writer, progress)?;
    xml.lifetime_ack(port, XmlCmdLifetime::CmdEnd)?;

    debug!("Flash read completed, 0x{:X} bytes read.", size);

    Ok(())
}

pub fn write_flash<P, R, F>(
    xml: &mut Xml,
    port: &mut P,
    addr: u64,
    size: u64,
    section: PartitionKind,
    reader: R,
    progress: F,
) -> Result<()>
where
    P: MtkPort,
    R: Reader,
    F: ProgressCallback,
{
    debug!("Writing flash at address {:#X} with size {:#X}", addr, size);

    xmlcmd!(xml, port, WriteFlash, section, size, addr)?;
    xml.file_system_op(port, FileSystemOp::FileSize(size))?;
    xml.progress_report(port, size, NOOP_PROGRESS)?; // Pre-erase
    xml.download_data(port, size, reader, progress)?;
    xml.lifetime_ack(port, XmlCmdLifetime::CmdEnd)?;

    debug!("Flash write completed, 0x{:X} bytes written.", size);

    Ok(())
}

pub fn erase_flash<P, F>(
    xml: &mut Xml,
    port: &mut P,
    addr: u64,
    size: u64,
    section: PartitionKind,
    progress: F,
) -> Result<()>
where
    P: MtkPort,
    F: ProgressCallback,
{
    debug!("Erasing flash at address {:#X} with size {:#X}", addr, size);

    xmlcmd!(xml, port, EraseFlash, section, size, addr)?;
    xml.progress_report(port, size, progress)?;
    xml.lifetime_ack(port, XmlCmdLifetime::CmdEnd)?;

    debug!("Flash erase completed, 0x{:X} bytes erased.", size);

    Ok(())
}

pub fn read_partition<P, W, F>(
    xml: &mut Xml,
    port: &mut P,
    part_name: &str,
    writer: W,
    progress: F,
) -> Result<()>
where
    P: MtkPort,
    W: Writer,
    F: ProgressCallback,
{
    debug!("Starting readback of partition '{}'", part_name);

    xmlcmd!(xml, port, ReadPartition, part_name, part_name)?;
    let read = xml.upload_data(port, 0, writer, progress)?;
    xml.lifetime_ack(port, XmlCmdLifetime::CmdEnd)?;

    debug!("Upload completed, 0x{:X} bytes received.", read);

    Ok(())
}

pub fn write_partition<P, R, F>(
    xml: &mut Xml,
    port: &mut P,
    part_name: &str,
    size: u64,
    mut reader: R,
    mut progress: F,
) -> Result<()>
where
    P: MtkPort,
    R: Reader,
    F: ProgressCallback,
{
    debug!("Starting download to partition '{}' with size {:#X}", part_name, size);

    #[cfg(feature = "exploits")]
    let (dl_timeout, idle_timeout) = if heapbait_flash::skip_gpt_enabled()
        || std::env::var("HEAPBAIT_FLASH_IMG").is_ok()
    {
        let dl = heapbait_flash::flash_write_timeout(size);
        let idle = heapbait_flash::flash_idle_read_timeout();
        debug!(
            "[HeapBait] WRITE: idle {:?} per XML, chunk {:?} for 0x{size:X} bytes",
            idle, dl
        );
        (dl, idle)
    } else {
        (MAX_TIMEOUT, MAX_TIMEOUT)
    };
    #[cfg(not(feature = "exploits"))]
    let (dl_timeout, idle_timeout) = (MAX_TIMEOUT, MAX_TIMEOUT);

    let prev_timeout = port.get_timeout();
    port.set_timeout(idle_timeout).ok();

    let result = (|| {
        let pre_erase = match std::env::var("HEAPBAIT_PRE_ERASE") {
            Ok(v) if v.eq_ignore_ascii_case("no") => "NO",
            _ => "YES",
        };
        // HeapBait only: push `source_file` past the DA's cached 0xC00 XML
        // escape buffer so the first FILE-SYS-OP (the `.sig` probe) cannot
        // memset the name chunk. Normal flashing keeps the XML small.
        let (pad, source_file) = if heapbait_flash::skip_gpt_enabled()
            || std::env::var("HEAPBAIT_FLASH_IMG").is_ok()
        {
            let pad_len = std::env::var("HEAPBAIT_WRITE_PAD_LEN")
                .ok()
                .and_then(|v| {
                    if let Some(hex) = v.strip_prefix("0x").or_else(|| v.strip_prefix("0X")) {
                        usize::from_str_radix(hex, 16).ok()
                    } else {
                        v.parse().ok()
                    }
                })
                .unwrap_or(0xBFF)
                .min(0x8000);
            let source_file = std::env::var("HEAPBAIT_WRITE_SOURCE_FILE")
                .ok()
                .filter(|v| !v.is_empty())
                .unwrap_or_else(|| format!("{part_name}.bin"));
            let pad = "A".repeat(pad_len);
            log::info!(
                "[HeapBait] WRITE pad=0x{pad_len:X} source_file={source_file} pre_erase={pre_erase}"
            );
            (pad, source_file)
        } else {
            (String::new(), format!("{part_name}.bin"))
        };
        let cmd = WritePartition::new(part_name, pad, source_file).with_pre_erase(pre_erase);
        xml.send_cmd(port, &cmd)?;

        Ok::<(), crate::error::Error>(())
    })();

    if let Err(e) = result {
        port.set_timeout(prev_timeout).ok();
        return Err(e);
    }

    let mut write_result = Ok(());

    'write: loop {
        let resp = match xml.read_data(port) {
            Ok(r) => r,
            Err(e) => {
                port.set_timeout(prev_timeout).ok();
                return Err(e);
            }
        };
        if memmem::find(&resp, CMD_END).is_some() {
            xml.ack(port, None)?;

            let resp = String::from_utf8_lossy(&resp);
            let result = get_tag::<String>(&resp, "arg/result")?;

            if result != "OK" {
                let err_msg = get_tag::<String>(&resp, "arg/message").unwrap_or_default();
                port.set_timeout(prev_timeout).ok();
                return Err(XmlErrorKind::Other(err_msg).into());
            }

            break 'write;
        }

        let resp = String::from_utf8_lossy(&resp);
        let cmd: String = get_tag(&resp, "command")?;

        match cmd.as_str() {
            CMD_PROGRESS_REPORT => {
                xml.process_progress_report(port, &resp, NOOP_PROGRESS)?;
            }
            CMD_FILE_SYSTEM_OP => {
                let fs_key: String = get_tag(&resp, "arg/key")?;
                #[cfg(feature = "exploits")]
                if heapbait_flash::skip_gpt_enabled() {
                    log::info!("[HeapBait] WRITE FILE-SYS-OP key={fs_key}");
                }
                let op = FileSystemOp::from(fs_key.as_str());

                xml.process_file_sys_op(port, &resp, op)?;
            }
            CMD_DOWNLOAD_FILE => {
                #[cfg(feature = "exploits")]
                if heapbait_flash::skip_gpt_enabled() {
                    log::info!("[HeapBait] WRITE CMD:DOWNLOAD-FILE mulai (0x{size:X} byte)");
                }
                port.set_timeout(dl_timeout).ok();
                let dl = xml.process_download_data(
                    port,
                    &resp,
                    size,
                    dl_timeout,
                    &mut reader,
                    &mut progress,
                );
                port.set_timeout(idle_timeout).ok();
                if let Err(e) = dl {
                    write_result = Err(e);
                    break 'write;
                }
            }
            _ => {
                write_result = Err(XmlErrorKind::UnsupportedCmd.into());
                break 'write;
            }
        }
    }

    port.set_timeout(prev_timeout).ok();
    write_result?;

    debug!("Download completed, {:#X} bytes sent.", size);
    Ok(())
}

pub fn format_partition<P, F>(
    xml: &mut Xml,
    port: &mut P,
    part_name: &str,
    progress: F,
) -> Result<()>
where
    P: MtkPort,
    F: ProgressCallback,
{
    debug!("Formatting partition '{}'", part_name);

    xmlcmd!(xml, port, ErasePartition, part_name)?;
    xml.progress_report(port, 0, progress)?;
    xml.lifetime_ack(port, XmlCmdLifetime::CmdEnd)?;

    debug!("Partition '{}' formatted.", part_name);

    Ok(())
}

pub fn flash_scatter<P, F, R, W, S, K>(
    xml: &mut Xml,
    port: &mut P,
    scatter: &str,
    mut reader_source: S,
    mut writer_sink: K,
    mut progress: F,
) -> Result<()>
where
    P: MtkPort,
    R: Reader,
    W: Writer,
    S: ReaderSource<R>,
    K: WriterSink<W>,
    F: ProgressCallback,
{
    const RECORD_FILE: &str = "record-file";

    let scatter_file = ScatterFile::from_xml(scatter)?;
    let storage = xml.get_storage(port).ok_or(ProtocolError::CannotGetStorageInfo)?;

    debug!("Flashing from scatter file");

    let parts = scatter_file.partitions_by_storage(storage.kind());

    if parts.is_empty() {
        return Err(PenumbraError::ScatterFileNoParts.into());
    }

    let protected_parts = parts.iter().filter(|p| p.is_protected()).count();

    debug!(
        "Scatter file contains {} partitions for storage type {:?}, {} of which are protected.",
        parts.len(),
        storage.kind(),
        protected_parts
    );

    xmlcmd!(xml, port, FlashUpdate)?;

    xml.download_data(port, scatter.len() as u64, scatter.as_bytes(), NOOP_PROGRESS)?;

    let mut total_bytes = 0u64;
    for part in parts.iter().filter(|p| p.download) {
        if let Some(path) = &part.path
            && let Ok((_, size)) = reader_source(&path.to_string_lossy())
        {
            total_bytes = total_bytes.checked_add(size).ok_or(PenumbraError::TotalSizeOverflow)?;
        }
    }

    let mut rcd: Option<ProtectedRecord> = None;
    let mut global_written: u64 = 0;

    let partition_name = |resp: &str| -> String {
        get_tag::<String>(resp, "arg/info")
            .unwrap_or_default()
            .split_whitespace()
            .next()
            .unwrap_or_default()
            .to_owned()
    };

    let total = total_bytes;
    progress(0, total);

    loop {
        let resp = xml.read_data(port)?;
        if memmem::find(&resp, CMD_END).is_some() {
            // Force the protocol to refetch PGPT on new operations
            xml.get_devinfo().set_partitions(vec![]);
            // Final ack so the DA can send CMD:START next
            xml.ack(port, None)?;

            let resp = String::from_utf8_lossy(&resp);
            let result = get_tag::<String>(&resp, "arg/result")?;

            if result != "OK" {
                let err_msg = get_tag::<String>(&resp, "arg/message").unwrap_or_default();
                return Err(XmlErrorKind::Other(err_msg).into());
            }

            break Ok(());
        }

        let resp = String::from_utf8_lossy(&resp);
        let cmd: String = get_tag(&resp, "command")?;

        debug!("Received {} command.", cmd);

        let mut file_progress = |file_written: u64, _file_total: u64| {
            progress(global_written.saturating_add(file_written), total);
        };

        match cmd.as_str() {
            CMD_DOWNLOAD_FILE => {
                let file_path = get_tag::<String>(&resp, "arg/source_file")?;

                xml.activity.set(Activity::Flashing { partition: partition_name(&resp) });

                let (reader, size) = reader_source(&file_path)?;

                let reader = reader.peek_bytes::<4>()?;

                let is_sparse = is_sparse(reader.peeked_bytes());

                // The DA can hang during sparse image flashing while unsparsing, an opeartion
                // that can take long (from tests even more than 40s!!).
                // To avoid this, setting a longer timeout will prevent the chunk from being
                // dropped.
                let timeout = if is_sparse { SPARSE_TIMEOUT } else { MAX_TIMEOUT };

                xml.process_download_data(port, &resp, size, timeout, reader, &mut file_progress)?;

                global_written =
                    global_written.checked_add(size).ok_or(PenumbraError::TotalSizeOverflow)?;

                // The DA, after writing a sparse image, will hang for a few seconds, more than
                // the default MIN_TIMEOUT.
                // This will cause the next read in the loop to timeout, interrupting the flashing
                // process. As a fix, we set the timeout to MAX before we start the
                // next read in the loop.
                if is_sparse {
                    port.set_timeout(MAX_TIMEOUT)?;
                }
            }

            CMD_UPLOAD_FILE => {
                let file_path = get_tag::<String>(&resp, "arg/target_file")?;
                let info = get_tag::<String>(&resp, "arg/info").unwrap_or_default();

                xml.activity.set(Activity::Reading { partition: partition_name(&resp) });

                let uploaded_bytes = if info == RECORD_FILE && rcd.is_none() {
                    let mut record_bytes = [0u8; size_of::<ProtectedRecord>()];

                    let bytes = xml.process_upload_data(
                        port,
                        &resp,
                        record_bytes.as_mut_slice(),
                        &mut file_progress,
                    )?;

                    if let Some(parsed_record) = ProtectedRecord::from_bytes(&record_bytes) {
                        for section in parsed_record.list.iter().take(parsed_record.count as usize)
                        {
                            if section.changed == PartitionChangedStatus::Unchanged {
                                continue;
                            }

                            let part_name = section.part_name();

                            if let Some(part) =
                                parts.iter().find(|part| part.part.name == part_name)
                            {
                                total_bytes = total_bytes
                                    .checked_add(
                                        part.part
                                            .size
                                            .checked_mul(2)
                                            .ok_or(PenumbraError::TotalSizeOverflow)?,
                                    )
                                    .ok_or(PenumbraError::TotalSizeOverflow)?;
                            }
                        }

                        rcd = Some(parsed_record);

                        progress(global_written.saturating_add(bytes), total_bytes);
                    }

                    bytes
                } else {
                    let writer = writer_sink(&file_path)?;

                    xml.process_upload_data(port, &resp, writer, &mut file_progress)?
                };

                global_written = global_written
                    .checked_add(uploaded_bytes)
                    .ok_or(PenumbraError::TotalSizeOverflow)?;
            }
            CMD_PROGRESS_REPORT => {
                let message = get_tag::<String>(&resp, "arg/message").unwrap_or_default();

                xml.activity.set(Activity::Erasing { partition: message });
                xml.process_progress_report(port, &resp, NOOP_PROGRESS)?
            }
            CMD_FILE_SYSTEM_OP => {
                let op: String = get_tag(&resp, "arg/key")?;
                let op = FileSystemOp::from(op.as_str());

                port.set_timeout(MAX_TIMEOUT)?;
                xml.process_file_sys_op(port, &resp, op)?;
            }
            _ => return Err(XmlErrorKind::UnsupportedCmd.into()),
        }
    }
}
