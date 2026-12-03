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
pub struct PlRead32Args {
    /// Physical address in preloader (e.g. CN7c target_config RAM @ 0x1F80998).
    #[clap(value_parser = maybe_hex::<u32>)]
    pub address: u32,
}

impl CommandMetadata for PlRead32Args {
    fn visible_aliases() -> &'static [&'static str] {
        &["pl-rr", "pl-rw"]
    }

    fn about() -> &'static str {
        "Read a 32-bit word from preloader RAM (no DA upload)."
    }

    fn long_about() -> &'static str {
        "Handshake with preloader and issue READ32. Does not upload a Download Agent.
        Use before send_da experiments (e.g. target_config @ 0x1F80998 on CN7c)."
    }
}

impl DeviceCommand for PlRead32Args {
    fn run<P: MtkPort>(&self, dev: &mut Device<P>, state: &mut PersistedDeviceState) -> Result<()> {
        if state.connection_type == CONN_DA || dev.get_connection_type() == ConnectionType::Da {
            bail!(
                "Device is in DA mode. Power off, enter preloader (Vol− + USB), and run again without a prior DA session."
            );
        }

        let cfg = dev.devinfo().target_config();
        if (cfg & 0x20) != 0 {
            log::warn!(
                "MemReadAuth is set (target_config=0x{:08X}). Arbitrary READ32 often hangs \
                 or times out on DAA devices — not the same as GET_TARGET_CONFIG.",
                cfg
            );
        }

        match dev.pl_read32(self.address) {
            Ok(value) => {
                info!(
                    "Preloader read32: 0x{:08X} = 0x{:08X}",
                    self.address, value
                );
            }
            Err(e) => {
                let msg = e.to_string();
                if msg.contains("Timeout") {
                    bail!(
                        "READ32 timed out @ 0x{:08X}. On CN7c with DAA this usually means the \
                         address is blocked (MemReadAuth). Policy RAM 0x1F80998 is not reachable \
                         via USB READ32 here — use GET_TARGET_CONFIG / BROM path instead. ({msg})",
                        self.address
                    );
                }
                return Err(e.into());
            }
        }

        Ok(())
    }
}