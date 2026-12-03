/*
    SPDX-License-Identifier: AGPL-3.0-or-later
    SPDX-FileCopyrightText: 2026 Shomy
*/
use anyhow::Result;
use clap::Args;
use log::info;
use penumbra::{Device, MtkPort};

use crate::cli::DeviceCommand;
use crate::cli::common::CommandMetadata;
use crate::cli::state::PersistedDeviceState;

#[derive(Args, Debug)]
pub struct PlConfigArgs {}

impl CommandMetadata for PlConfigArgs {
    fn visible_aliases() -> &'static [&'static str] {
        &["pl-tgt", "target-config"]
    }

    fn about() -> &'static str {
        "Print preloader GET_TARGET_CONFIG (0xD8) from handshake — no READ32."
    }

    fn long_about() -> &'static str {
        "On DAA devices, arbitrary READ32 (e.g. 0x1F80998) often times out when MemReadAuth is set.
        This command only reports the config returned during init."
    }
}

impl DeviceCommand for PlConfigArgs {
    fn run<P: MtkPort>(&self, dev: &mut Device<P>, state: &mut PersistedDeviceState) -> Result<()> {
        let cfg = dev.devinfo().target_config();
        info!("Target config (GET 0xD8): 0x{:08X}", cfg);
        info!("  SBC: {}", cfg & 0x1 != 0);
        info!("  SLA: {}", cfg & 0x2 != 0);
        info!("  DAA: {}", cfg & 0x4 != 0);
        info!("  MemReadAuth: {}", cfg & 0x20 != 0);
        info!("  MemWriteAuth: {}", cfg & 0x40 != 0);
        info!(
            "Note: send_da da_policy_chk may still use RAM @ 0x1F80998 internally; \
             USB READ32 to that VA is usually blocked when MemReadAuth is on."
        );
        let _ = state;
        Ok(())
    }
}