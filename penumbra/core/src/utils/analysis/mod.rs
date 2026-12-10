/*
    SPDX-License-Identifier: AGPL-3.0-or-later
    SPDX-FileCopyrightText: 2025-2026 Shomy
*/

// I'd rather avoid warnings here, since most
// of these are unused for the time being.
#![allow(dead_code)]

pub mod aarch64;
pub mod arm;
pub mod thumb;

use std::ops::Range;

pub use aarch64::Aarch64Analyzer;
pub use arm::ArmAnalyzer;
use enum_dispatch::enum_dispatch;
pub use thumb::Thumb2Analyzer;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Arch {
    Arm,
    Aarch64,
    Thumb2,
}

impl Arch {
    pub const fn is_arm64(self) -> bool {
        matches!(self, Self::Aarch64)
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum InsnKind {
    Call(u64),
    Branch(u64),
    CallReg(u8),
    BranchReg(u8),
    MovImm { rd: u8, imm: u64 },
    Load { rt: u8, rn: u8, imm: i64 },
    Literal { rt: u8, addr: u64 },
    Store { rt: u8, rn: u8, imm: i64 },
    Other,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Insn {
    pub off: usize,
    pub va: u64,
    pub len: usize,
    pub kind: InsnKind,
    pub rd: Option<u8>,
}

impl Insn {
    pub const fn call_target(&self) -> Option<u64> {
        match self.kind {
            InsnKind::Call(target) => Some(target),
            _ => None,
        }
    }

    pub const fn branch_target(&self) -> Option<u64> {
        match self.kind {
            InsnKind::Branch(target) => Some(target),
            _ => None,
        }
    }

    pub const fn store(&self) -> Option<(u8, u8, i64)> {
        match self.kind {
            InsnKind::Store { rt, rn, imm } => Some((rt, rn, imm)),
            _ => None,
        }
    }

    pub fn writes(&self, reg: u8) -> bool {
        self.rd == Some(reg)
    }
}

#[derive(Clone)]
pub struct Insns<'a> {
    analyzer: &'a dyn ArchAnalyzer,
    off: usize,
    end: usize,
}

impl<'a> Insns<'a> {
    pub fn new(analyzer: &'a dyn ArchAnalyzer, range: Range<usize>) -> Self {
        Self { analyzer, off: range.start, end: range.end }
    }

    pub fn calls(self) -> impl Iterator<Item = u64> + 'a {
        self.filter_map(|insn| insn.call_target())
    }

    pub fn globals(self) -> impl Iterator<Item = u64> + 'a {
        let analyzer = self.analyzer;

        self.filter_map(move |insn| analyzer.global(insn.off).map(|(_, addr)| addr))
    }
}

impl Iterator for Insns<'_> {
    type Item = Insn;

    fn next(&mut self) -> Option<Self::Item> {
        if self.off >= self.end {
            return None;
        }

        let insn = self.analyzer.insn(self.off)?;
        self.off += insn.len;

        Some(insn)
    }
}

/// Architecture-agnostic binary analysis trait.
#[enum_dispatch]
pub trait ArchAnalyzer {
    /// Returns the underlying binary data.
    fn data(&self) -> &[u8];

    fn arch(&self) -> Arch;

    /// Returns the length of the binary data.
    fn len(&self) -> usize {
        self.data().len()
    }

    /// Returns true if the binary data is empty.
    fn is_empty(&self) -> bool {
        self.data().is_empty()
    }

    /// Reads a little-endian u32 at the given offset.
    fn read_u32(&self, offset: usize) -> Option<u32> {
        let bytes = self.data().get(offset..offset + 4)?;
        Some(u32::from_le_bytes([bytes[0], bytes[1], bytes[2], bytes[3]]))
    }

    /// Converts a virtual address to a file offset.
    fn va_to_off(&self, va: u64) -> Option<usize>;

    /// Converts a file offset to a virtual address.
    fn off_to_va(&self, offset: usize) -> Option<u64>;

    /// Finds the file offset of the start of a function that references a specific string.
    fn fn_from_str(&self, s: &str) -> Option<usize>;

    /// Finds a function pointer passed as an argument to a call that follows a string reference.
    fn find_call_arg_from_string(&self, s: &str, arg_idx: u8) -> Option<u64>;

    /// Returns the target address (VA) of a BL instruction at the given offset.
    fn bl_target(&self, offset: usize) -> Option<u64>;

    /// Returns the target address (VA) of a B instruction at the given offset.
    fn b_target(&self, offset: usize) -> Option<u64>;

    /// Finds the next BL instruction from the given file offset.
    fn next_bl_from_off(&self, offset: usize) -> Option<usize>;

    /// Finds the next B instruction from the given file offset.
    fn next_b_from_off(&self, offset: usize) -> Option<usize>;

    /// Finds the first reference to the given string, returning the file offset.
    fn str_xref(&self, target_str: &str) -> Option<usize>;

    /// Finds the start of a function containing the given offset.
    fn fn_from_off(&self, offset: usize) -> Option<usize>;

    /// Finds the value of a register at a given offset, looking back a certain number of
    /// instructions.
    fn reg_value(&self, offset: usize, reg: u8, lookback: usize) -> Option<u64>;

    /// Finds the first bl instruction before offset
    fn prev_bl_from_off(&self, offset: usize) -> Option<usize>;

    /// Returns the value of a register of an instruction, after following back the changes
    fn reg_at(&self, insn: &Insn, reg: u8) -> Option<u64> {
        const LOOKBACK: usize = 64;

        let start =
            self.fn_from_off(insn.off).unwrap_or_else(|| insn.off.saturating_sub(LOOKBACK * 4));

        self.reg_value(insn.off, reg, (insn.off - start) / 4 + 1)
    }

    /// Returns the register and the global's address, at offset.
    fn global(&self, offset: usize) -> Option<(u8, u64)>;

    /// Decodes the instruction at offset
    fn insn(&self, offset: usize) -> Option<Insn>;

    /// Iterator of instructions
    fn insns(&self, range: Range<usize>) -> Insns<'_>;

    /// Iterator of instructions from a offset
    fn insns_from(&self, offset: usize) -> Insns<'_> {
        self.insns(offset..self.len())
    }

    /// Returns the file offset target of a BL instruction.
    fn bl_target_off(&self, offset: usize) -> Option<usize> {
        let va = self.bl_target(offset)?;
        self.va_to_off(va)
    }
}

#[enum_dispatch(ArchAnalyzer)]
pub enum Analyzer {
    Aarch64(Aarch64Analyzer),
    Arm(ArmAnalyzer),
    Thumb2(Thumb2Analyzer),
}
