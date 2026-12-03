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
pub struct WdtArgs {}

impl CommandMetadata for WdtArgs {
    fn about() -> &'static str {
        "Set WDT bootmode to fastboot (0x1c00b024=0x3) dari preloader."
    }

    fn long_about() -> &'static str {
        "Write WDT bootmode register langsung, buat masuk fastboot (bukan fastbootd)."
    }
}

impl DeviceCommand for WdtArgs {
    fn run<P: MtkPort>(&self, dev: &mut Device<P>, _state: &mut PersistedDeviceState) -> Result<()> {
        info!("Setting WDT bootmode (fastboot)...");
        dev.wdt_fastboot()?;
        info!("Done. Cabut USB / power-cycle, lalu tahan Volume Down pas reboot.");
        Ok(())
    }
}