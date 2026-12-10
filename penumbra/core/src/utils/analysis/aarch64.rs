/*
    SPDX-License-Identifier: AGPL-3.0-or-later
    SPDX-FileCopyrightText: 2025-2026 Shomy
*/

use std::ops::Range;

use memchr::memmem;

use super::{ArchAnalyzer, Insn, InsnKind, Insns};
use crate::utils::analysis::Arch;

pub struct Aarch64Analyzer {
    data: Box<[u8]>,
    base_addr: u64,
}

impl Aarch64Analyzer {
    pub const fn new(data: Box<[u8]>, base_addr: u64) -> Self {
        Self { data, base_addr }
    }

    /// Decodes a single instruction (raw 32-bit masks, tanpa crate decoder).
    fn decode_insn(&self, offset: usize) -> Option<Insn> {
        let instr = self.read_u32(offset)?;
        let va = self.off_to_va(offset)?;

        let kind = if (instr & 0xFC000000) == 0x94000000 {
            InsnKind::Call(va.wrapping_add(decode_imm26(instr)))
        } else if (instr & 0xFC000000) == 0x14000000 {
            InsnKind::Branch(va.wrapping_add(decode_imm26(instr)))
        } else if (instr & 0xFFFFFC1F) == 0xD63F0000 {
            InsnKind::CallReg(((instr >> 5) & 0x1F) as u8)
        } else if (instr & 0xFFFFFC1F) == 0xD61F0000 {
            InsnKind::BranchReg(((instr >> 5) & 0x1F) as u8)
        } else if (instr & 0xFF800000) == 0xD2800000 {
            // MOVZ Xd, #imm16
            InsnKind::MovImm { rd: (instr & 0x1F) as u8, imm: u64::from((instr >> 5) & 0xFFFF) }
        } else if (instr & 0xFFC00000) == 0xF9400000 {
            // LDR Xt, [Xn, #imm]
            InsnKind::Load {
                rt: (instr & 0x1F) as u8,
                rn: ((instr >> 5) & 0x1F) as u8,
                imm: i64::from((instr >> 10) & 0xFFF) * 8,
            }
        } else if (instr & 0xFFC00000) == 0xF9000000 {
            // STR Xt, [Xn, #imm]
            InsnKind::Store {
                rt: (instr & 0x1F) as u8,
                rn: ((instr >> 5) & 0x1F) as u8,
                imm: i64::from((instr >> 10) & 0xFFF) * 8,
            }
        } else {
            InsnKind::Other
        };

        Some(Insn { off: offset, va, len: 4, kind, rd: None })
    }

    // SUB X31, X31, #imm (sub sp)
    const fn is_sub_sp(instr: u32) -> bool {
        (instr & 0xFFC003FF) == 0xD10003FF
    }

    // STP X29, X30, [X31, #imm]
    const fn is_stp_fp(instr: u32) -> bool {
        (instr & 0xFFC07FFF) == 0xA9807BFD
    }

    fn encode_movz(rd: u8, imm: u16) -> u32 {
        0xD2800000 | u32::from(imm) << 5 | u32::from(rd)
    }

    fn encode_branch(&self, offset: usize, target: u64, op: u32) -> Option<[u8; 4]> {
        let delta = target.wrapping_sub(self.off_to_va(offset)?) as i64;

        if delta % 4 != 0 || !(-(1 << 27)..1 << 27).contains(&delta) {
            return None;
        }

        Some((op | (delta >> 2) as u32 & 0x03FFFFFF).to_le_bytes())
    }

    /// Decodes ADRP instruction.
    ///
    /// Returns (page_address, destination_register)
    fn decode_adrp(&self, instr: u32, pc: u64) -> Option<(u64, u8)> {
        if (instr & 0x9F000000) != 0x90000000 {
            return None;
        }

        let rd = (instr & 0x1F) as u8;
        let immlo = ((instr >> 29) & 0x3) as i64;
        let immhi = ((instr >> 5) & 0x7FFFF) as i64;

        let mut imm = (immhi << 2) | immlo;
        if imm & 0x100000 != 0 {
            imm -= 0x200000;
        }

        Some(((pc & !0xFFF).wrapping_add_signed(imm << 12), rd))
    }

    /// Decodes ADR instruction (raw mask).
    fn decode_adr(&self, instr: u32, pc: u64) -> Option<(u64, u8)> {
        if (instr & 0x9F000000) != 0x10000000 {
            return None;
        }

        let rd = (instr & 0x1F) as u8;
        let immlo = ((instr >> 29) & 0x3) as i64;
        let immhi = ((instr >> 5) & 0x7FFFF) as i64;

        let mut imm = (immhi << 2) | immlo;
        if imm & 0x100000 != 0 {
            imm -= 0x200000;
        }

        Some((pc.wrapping_add_signed(imm), rd))
    }

    /// Decodes ADD Xd, Xn, #imm (raw mask).
    fn decode_add_imm(&self, instr: u32) -> Option<(u8, u8, u32)> {
        if (instr & 0xFFC00000) != 0x91000000 {
            return None;
        }

        let imm = (instr >> 10) & 0xFFF;
        let shift = (instr >> 22) & 0x3;

        Some((((instr >> 5) & 0x1F) as u8, (instr & 0x1F) as u8, imm << (12 * shift)))
    }

    /// Decodes B and BL instructions.
    ///
    /// Returns the target address.
    fn decode_branch(&self, instr: u32, pc: u64) -> Option<(u32, u64)> {
        let op = instr & 0xFC000000;
        if op != 0x94000000 && op != 0x14000000 {
            return None;
        }

        Some((op, pc.wrapping_add(decode_imm26(instr))))
    }

    fn decode_branch_reg(&self, instr: u32) -> Option<(u32, u8)> {
        let op = instr & 0xFFFFFC1F;
        if op != 0xD63F0000 && op != 0xD61F0000 {
            return None;
        }

        Some((op, ((instr >> 5) & 0x1F) as u8))
    }

    fn decode_movz(&self, instr: u32) -> Option<(u8, u64)> {
        if (instr & 0xFF800000) != 0xD2800000 {
            return None;
        }

        Some(((instr & 0x1F) as u8, u64::from((instr >> 5) & 0xFFFF)))
    }

    fn decode_str_imm(&self, instr: u32) -> Option<(u8, u8, i64)> {
        if (instr & 0xFFC00000) != 0xF9000000 {
            return None;
        }

        Some((
            (instr & 0x1F) as u8,
            ((instr >> 5) & 0x1F) as u8,
            i64::from((instr >> 10) & 0xFFF) * 8,
        ))
    }

    /// Decodes MOV register instruction (ORR Xd, XZR, Xm).
    ///
    /// Returns (source_register, destination_register)
    fn decode_mov_register(&self, instr: u32) -> Option<(u8, u8)> {
        if (instr & 0xFFE0FFE0) != 0xAA0003E0 {
            return None;
        }

        Some((((instr >> 16) & 0x1F) as u8, (instr & 0x1F) as u8))
    }

    fn find_string(&self, s: &str) -> Option<usize> {
        memmem::find(&self.data, s.as_bytes())
    }

    fn find_string_xref_inner(&self, s: &str) -> Option<usize> {
        let off = self.find_string(s)?;
        let va = self.base_addr + off as u64;
        let page = va & !0xFFF;

        for off in (0..self.data.len()).step_by(4) {
            let instr = self.read_u32(off)?;
            let pc = self.base_addr + off as u64;

            let (adrp_page, reg) = match self.decode_adrp(instr, pc) {
                Some(v) => v,
                None => continue,
            };

            if adrp_page != page {
                continue;
            }

            if let Some(add_off) = self.find_matching_add(off, reg, va) {
                return Some(add_off);
            }
        }

        (0..self.data.len()).step_by(4).find(|&off| {
            self.read_u32(off)
                .and_then(|instr| self.decode_adr(instr, self.base_addr + off as u64))
                .is_some_and(|(addr, _)| addr == va)
        })
    }

    fn find_matching_add(&self, base: usize, reg: u8, va: u64) -> Option<usize> {
        for off in (base + 4..base + 64).step_by(4) {
            let instr = self.read_u32(off)?;
            let (rn, _rd, imm) = match self.decode_add_imm(instr) {
                Some(decoded) => decoded,
                None => continue,
            };

            if rn == reg && (va & !0xFFF) + imm as u64 == va {
                return Some(off);
            }
        }
        None
    }

    fn find_function_start(&self, from: usize) -> Option<usize> {
        const LIMIT: usize = 0x5000;
        let end = from.saturating_sub(LIMIT);

        for off in (end..=from).rev().step_by(4) {
            let instr = self.read_u32(off)?;

            if off >= 4 {
                let prev = self.read_u32(off - 4)?;

                // Pointer authentication
                if prev == 0xD503233F || prev == 0xD503237F {
                    return Some(off - 4);
                }

                // Sub SP before STP
                if Self::is_sub_sp(prev) && Self::is_stp_fp(instr) {
                    return Some(off - 4);
                }
            }

            if Self::is_stp_fp(instr) {
                return Some(off);
            }
        }

        None
    }

    /// Resolves the ADRP part of an ADD instruction by scanning backwards.
    fn resolve_adrp_part(&self, from: usize, limit: usize, reg: u8, imm: u32) -> Option<u64> {
        if from < limit {
            return None;
        }

        let mut off = from;

        loop {
            let instr = self.read_u32(off)?;
            let pc = self.base_addr + off as u64;

            if let Some((page, rd)) = self.decode_adrp(instr, pc)
                && rd == reg
            {
                return Some(page + imm as u64);
            }

            if off <= limit || off < 4 {
                break;
            }
            off -= 4;
        }

        None
    }
}

impl ArchAnalyzer for Aarch64Analyzer {
    fn va_to_off(&self, va: u64) -> Option<usize> {
        va.checked_sub(self.base_addr)
            .and_then(|o| usize::try_from(o).ok())
            .filter(|&o| o < self.data.len())
    }

    fn off_to_va(&self, offset: usize) -> Option<u64> {
        if offset < self.data.len() { Some(self.base_addr + offset as u64) } else { None }
    }

    fn fn_from_str(&self, s: &str) -> Option<usize> {
        let xref = self.find_string_xref_inner(s)?;
        self.find_function_start(xref)
    }

    fn bl_target(&self, offset: usize) -> Option<u64> {
        let instr = self.read_u32(offset)?;
        let pc = self.off_to_va(offset)?;
        self.decode_branch(instr, pc).map(|(_, target)| target)
    }

    fn find_call_arg_from_string(&self, s: &str, arg: u8) -> Option<u64> {
        let start = self.find_string_xref_inner(s)?;

        for off in (start..self.data.len()).step_by(4) {
            let instr = self.read_u32(off)?;
            if (instr & 0xFC000000) == 0x94000000 {
                return self.reg_value(off, arg, 50);
            }
        }

        None
    }

    fn b_target(&self, offset: usize) -> Option<u64> {
        self.bl_target(offset)
    }

    fn next_bl_from_off(&self, offset: usize) -> Option<usize> {
        for off in (offset..self.data.len()).step_by(4) {
            let instr = self.read_u32(off)?;
            if (instr & 0xFC000000) == 0x94000000 {
                return Some(off);
            }
        }
        None
    }

    fn next_b_from_off(&self, offset: usize) -> Option<usize> {
        for off in (offset..self.data.len()).step_by(4) {
            let instr = self.read_u32(off)?;
            if (instr & 0xFC000000) == 0x14000000 {
                return Some(off);
            }
        }
        None
    }

    fn prev_bl_from_off(&self, offset: usize) -> Option<usize> {
        (0..offset).step_by(4).rev().find(|&off| {
            self.read_u32(off).is_some_and(|instr| (instr & 0xFC000000) == 0x94000000)
        })
    }

    fn str_xref(&self, s: &str) -> Option<usize> {
        self.find_string_xref_inner(s)
    }

    fn fn_from_off(&self, offset: usize) -> Option<usize> {
        self.find_function_start(offset)
    }

    fn insn(&self, offset: usize) -> Option<Insn> {
        self.decode_insn(offset)
    }

    fn global(&self, offset: usize) -> Option<(u8, u64)> {
        let instr = self.read_u32(offset)?;
        let pc = self.off_to_va(offset)?;

        if let Some((addr, rd)) = self.decode_adr(instr, pc) {
            return Some((rd, addr));
        }

        let (page, rd) = self.decode_adrp(instr, pc)?;

        for insn in self.insns(offset + 4..self.len()).take(16) {
            let lo = match insn.kind {
                InsnKind::Load { rn, imm, .. } | InsnKind::Store { rn, imm, .. } if rn == rd => imm,
                _ => match self.decode_add_imm(self.read_u32(insn.off)?) {
                    Some((rn, _, imm)) if rn == rd => i64::from(imm),
                    _ if insn.writes(rd) => return None,
                    _ => continue,
                },
            };

            return Some((rd, page.wrapping_add(lo as u64)));
        }

        None
    }

    fn insns(&self, range: Range<usize>) -> Insns<'_> {
        Insns::new(self, range)
    }


    fn data(&self) -> &[u8] {
        &self.data
    }

    fn arch(&self) -> Arch {
        Arch::Aarch64
    }

    /// Resolves the value of a register at a given offset by scanning backwards.
    fn reg_value(&self, at: usize, reg: u8, lookback: usize) -> Option<u64> {
        let start = at.saturating_sub(lookback * 4);
        let mut cur_reg = reg;

        for off in (start..=at).rev().step_by(4) {
            let instr = self.read_u32(off)?;

            if let Some((rn, rd, imm)) = self.decode_add_imm(instr)
                && rd == cur_reg
            {
                return self.resolve_adrp_part(off, start, rn, imm);
            }

            if let Some((page, rd)) = self.decode_adrp(instr, self.base_addr + off as u64)
                && rd == cur_reg
            {
                return Some(page);
            }

            if let Some((addr, rd)) = self.decode_adr(instr, self.base_addr + off as u64)
                && rd == cur_reg
            {
                return Some(addr);
            }

            if let Some((rm, rd)) = self.decode_mov_register(instr)
                && rd == cur_reg
            {
                cur_reg = rm;
            }
        }

        None
    }
}

fn decode_imm26(instr: u32) -> u64 {
    let imm = i64::from(instr & 0x03FF_FFFF);
    let imm = if imm & 0x0200_0000 != 0 { imm - 0x0400_0000 } else { imm };

    (imm * 4) as u64
}
