/*
    SPDX-License-Identifier: AGPL-3.0-or-later
    SPDX-FileCopyrightText: 2025-2026 Shomy
*/
#[macro_use]
mod macros;
mod cmd;
#[cfg(feature = "exploits")]
mod exts;
#[cfg(feature = "exploits")]
pub(crate) use exts::boot_extensions;
mod flash;
#[cfg(feature = "exploits")]
mod patch;
mod protocol;
mod storage;
pub use cmd::*;
#[cfg(feature = "exploits")]
pub use patch::{patch_da, patch_da1, patch_da2};
pub use protocol::Xml;
mod structs;
