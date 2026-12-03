#!/usr/bin/env python3
"""Dump DA2 WRITE-PARTITION, file-sys-op, and XML path xrefs."""
import struct
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x40000000
PATH = r'C:\CN7c\mt6878-cn7c\re\work\firmware_160SP03\da2_0x1375.bin'
data = open(PATH, 'rb').read()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)

def adrp_add_xrefs(va):
    page = va & ~0xFFF
    off = va & 0xFFF
    refs = []
    for i in range(0, len(data) - 8, 4):
        w = struct.unpack_from('<I', data, i)[0]
        if (w & 0x9F000000) != 0x90000000:
            continue
        rd = w & 0x1F
        immhi = (w >> 5) & 0x7FFFF
        immlo = (w >> 29) & 0x3
        imm = (immhi << 2) | immlo
        if imm & (1 << 20):
            imm -= (1 << 21)
        if ((BASE + i) & ~0xFFF) + (imm << 12) != page:
            continue
        w2 = struct.unpack_from('<I', data, i + 4)[0]
        if (w2 & 0xFFC00000) != 0x91000000:
            continue
        rn2 = (w2 >> 5) & 0x1F
        imm12 = (w2 >> 10) & 0xFFF
        if (w2 >> 22) & 1:
            imm12 <<= 12
        if rn2 == rd and imm12 == off:
            refs.append(BASE + i)
    return refs

def dump(va, length, title):
    print(f"\n===== {title} @ {va:#x} len {length:#x} =====")
    off = va - BASE
    for insn in md.disasm(data[off:off + length], va):
        print(f"{insn.address:#010x}: {insn.mnemonic:8s} {insn.op_str}")

for name, va in [("da/arg/partition", 0x40054E5D),
                 ("da/arg/source_file", 0x40054E6E),
                 ("da/arg/pre_erase", 0x40054E80)]:
    refs = adrp_add_xrefs(va)
    print(f"\n### {name} {va:#x} xrefs: {[hex(r) for r in refs]}")
    for r in refs:
        dump(r - 0x20, 0x80, f"xref {r:#x}")

dump(0x4000367C, 0x5F0, "WRITE-PARTITION handler")
dump(0x400368E8, 0x280, "file_sys_op")
dump(0x4003868C, 0x220, "name helper")
