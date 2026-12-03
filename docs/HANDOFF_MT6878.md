# HANDOFF — MT6878 (Tecno Camon 50 Pro 5G / 50 Ultra 5G) — flash vendor_boot_b

> Dokumen buat sesi berikutnya supaya bisa lanjut tanpa mulai dari nol.

## Tujuan
Device bootloop karena `vendor_boot_b` korup. Bootloader UNLOCKED. Mode yang bisa
diakses: **preloader** (`0x0E8D:0x2000`, power off + colok USB tanpa tombol).
Fastboot TIDAK bisa (vendor_boot rusak).

## Blocker utama
DA SLA: `Server is not authenticated. Locked.` (dari `da.log`). Butuh bypass code-exec
di DA2 buat patch security (kayak HeapBait), ATAU auth SLA berbayar (Transsion).

## Kenapa exploit penumbra buntu
| Exploit | Stage | Alasan buntu |
|---|---|---|
| Kamakiri/Linecode | BROM | BROM 64-bit (`has64bit=True`), payload `secpatcher` cuma 32-bit, alamat Kamakiri MT6878 kosong di mtkclient |
| Carbonara | DA1 | DA1 patched (`Found protection pattern`) |
| HeapBait | DA2 | DA patched — `fp_read_host_file` di-cap, string fix `"Dest XML file name buffer overflow"` ada di DA2 |

## File & path penting
- DA resmi (dipatch): `C:/CN7c/firmware/SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1/download_agent/DA_BR.bin`
- DA2 region: offset `0xc9144`, len `0x71b08`, code `0x71a08` (tanpa sig 0x100), addr `0x40000000`
- Payload source: `C:/CN7c/mtk-payloads` (secpatcher=Kamakiri 32bit, hakujoudai=HeapBait V6)
- mtkclient: `C:/CN7c/mtkclient` — config MT6878 di `mtkclient/config/brom_config.py:2094`
- Repo kerja: `C:/CN7c/penumbra-new`

## Temuan teknis DA2 (ARM64, addr 0x40000000)
- `free()` = `0x4000C7B4`: `ldp x8,x9,[x0,#-0x10]; str x9,[x8,#0x10]` → **single write** `[ptr+0x10]=size`.
- DPC callback (`cb`) = **`[0x40090038]`** (offset 8), arg = `[0x40090040]`. DPC check di `0x4000C124-0xC134` (`ldr x23,[x0,#8]; ldr x0,[x0,#0x10]; blr x23`).
- `get_cmd_dpc()` = `0x40003428` (return 0x40090030).
- `heap_init` = `0x4000C8D4`, heap base = **`0x4009F180`**, heap size = `0x32000000`.
- `fp_read_host_file` = `0x40035BF0` (ref string `"Download host file"` 0x40065C5D).
- String fix `"Dest XML file name buffer overflow"` = `0x40065B01` (dipakai deteksi `is_vulnerable`).
- HeapBait original (single-write) header benar: `ptr=dpc(0x40090028)`, `size=shellcode_addr`.

## Fix yang sudah diterapkan di penumbra-new
- `heapbait.rs` `is_vulnerable`: tambah cek string `b"Dest XML file name buffer overflow"` (array 4 pattern). Kompilasi bersih.
- (Revert swap sudah benar; redirect pakai `heap_base+0x10+SLED_OFF` juga sudah diterapkan sebelumnya.)

## Attack surface DA2 (34 command, sudah didump)
`CMD:DEBUG, DOWNLOAD-FILE, EMMC-CONTROL, END, ERASE-FLASH, ERASE-PARTITION,
FILE-SYS-OPERATION, FLASH-ALL, FLASH-UPDATE, GET-DA-INFO,
GET-DOWNLOADED-IMAGE-FEEDBACK, GET-HW-INFO, GET-SYS-PROPERTY, HOST-SUPPORTED-COMMANDS,
NOTIFY-INIT-HW, PROGRESS-REPORT, READ-EFUSE, READ-FLASH, READ-PARTITION,
READ-PARTITION-TABLE, REBOOT, SECURITY-GET-DEV-FW-INFO,
SECURITY-SET-ALLINONE-SIGNATURE, SECURITY-SET-FLASH-POLICY, SET-BOOT-MODE,
SET-HOST-INFO, START, UNKNOWN, UPLOAD-FILE, WRITE-EFUSE, WRITE-FLASH,
WRITE-PARTITION, WRITE-PARTITIONS, WRITE-PRIVATE-CERT`

## NEXT STEPS (belum dikerjakan)
1. **RE parser XML (`mxmlLoadString`)** — cari bug parsing (panjang tag/value nggak
   dibatesin). String template `<?xml...>` di `0x40057824` itu RESPONSE DA, bukan
   parser. Cari string tag polos (`"command"`, `"arg"`, `"version"` tanpa `<>`) buat
   nemuin fungsi parser.
2. **RE `CMD:WRITE-PRIVATE-CERT`** — cek apakah path ini skip SLA (tulis ke area security).
3. Kalau nemu primitive → boot shellcode `hakujoudai` (source di mtk-payloads) → patch SLA/SBC.

## Cara build & test
- Build CLI (tanpa TUI): `cargo build --no-default-features` (biar nggak ke-trigger TUI di Windows).
- Run (dari terminal PowerShell/cmd biar `is_launched_from_terminal()` true):
  `.\target\debug\antumbra.exe -b libusb -v -d "DA_BR.bin" download vendor_boot_b vendor_boot_b.img`
- Log debug → `antumbra.log`, log info → stdout.
- Setiap gagal = preloader stuck → power-cycle device (cabut + tahan power 10s + colok).