/*
    SPDX-License-Identifier: AGPL-3.0-or-later
    SPDX-FileCopyrightText: 2026 Shomy
*/
use anyhow::{Result, bail};
use clap::Args;
use clap_num::maybe_hex;
use log::{info, warn};
use penumbra::port::ConnectionType;
use penumbra::{Device, MtkPort};

use crate::cli::DeviceCommand;
use crate::cli::common::{CONN_DA, CommandMetadata};
use crate::cli::state::PersistedDeviceState;

#[derive(Args, Debug)]
pub struct PlBromProbeArgs {
    /// Policy RAM (CN7c send_da gate).
    #[arg(long, default_value = "0x1F80998", value_parser = maybe_hex::<u32>)]
    pub policy_addr: u32,
    /// WDT probe (often whitelisted).
    #[arg(long, default_value = "0x1c00b024", value_parser = maybe_hex::<u32>)]
    pub wdt_addr: u32,
}

impl CommandMetadata for PlBromProbeArgs {
    fn visible_aliases() -> &'static [&'static str] {
        &["brom-mem-probe"]
    }

    fn about() -> &'static str {
        "BROM: after one send_auth, probe READ32 addresses in the same session."
    }

    fn long_about() -> &'static str {
        "BROM allows auth once per boot. Requires -a. Does not upload DA (-d not needed)."
    }
}

impl DeviceCommand for PlBromProbeArgs {
    fn run<P: MtkPort>(&self, dev: &mut Device<P>, state: &mut PersistedDeviceState) -> Result<()> {
        if state.connection_type == CONN_DA || dev.get_connection_type() == ConnectionType::Da {
            bail!("Use from BROM/preloader only, not DA mode.");
        }

        let cfg = dev.devinfo().target_config();
        info!("Target config (GET 0xD8): 0x{:08X}", cfg);
        info!("  MemReadAuth: {}", cfg & 0x20 != 0);
        info!("  MemWriteAuth: {}", cfg & 0x40 != 0);

        if dev.get_connection_type() != ConnectionType::Brom {
            warn!(
                "Connection is {:?}, not Brom — READ32 may timeout like preloader.",
                dev.get_connection_type()
            );
        }

        for (label, addr) in [("WDT", self.wdt_addr), ("policy", self.policy_addr)] {
            match dev.pl_read32(addr) {
                Ok(v) => info!("READ32 {label} @ 0x{addr:08X} = 0x{v:08X}"),
                Err(e) => warn!("READ32 {label} @ 0x{addr:08X} failed: {e}"),
            }
        }

        Ok(())
    }
}