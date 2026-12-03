/*
    SPDX-License-Identifier: AGPL-3.0-or-later
    SPDX-FileCopyrightText: 2026 Shomy
*/
use anyhow::{Result, bail};
use clap::Args;
use clap_num::maybe_hex;
use log::info;
use penumbra::port::ConnectionType;
use penumbra::{Device, MtkPort};

use crate::cli::DeviceCommand;
use crate::cli::common::{CONN_DA, CommandMetadata};
use crate::cli::state::PersistedDeviceState;

#[derive(Args, Debug)]
pub struct PlWrite32Args {
    /// Physical address in preloader.
    #[clap(value_parser = maybe_hex::<u32>)]
    pub address: u32,
    /// Value to write.
    #[clap(value_parser = maybe_hex::<u32>)]
    pub value: u32,
}

impl CommandMetadata for PlWrite32Args {
    fn visible_aliases() -> &'static [&'static str] {
        &["pl-wr", "pl-ww"]
    }

    fn about() -> &'static str {
        "Write a 32-bit word in preloader RAM (no DA upload)."
    }

    fn long_about() -> &'static str {
        "Handshake with preloader and issue WRITE32. Risky: wrong address can brick the download path.
        On CN7c, policy experiments use 0x1F80998 only after pl-read32 and RE sign-off."
    }
}

impl DeviceCommand for PlWrite32Args {
    fn run<P: MtkPort>(&self, dev: &mut Device<P>, state: &mut PersistedDeviceState) -> Result<()> {
        if state.connection_type == CONN_DA || dev.get_connection_type() == ConnectionType::Da {
            bail!(
                "Device is in DA mode. Power off, enter preloader (Vol− + USB), and run again."
            );
        }

        dev.pl_write32(self.address, self.value)?;

        info!(
            "Preloader write32: 0x{:08X} := 0x{:08X}",
            self.address, self.value
        );

        Ok(())
    }
}