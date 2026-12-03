#!/usr/bin/env python3
"""Find callers of mxmlLoadString (0x40011d64) and related parse entry."""
import struct
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x40000000
PATH = r'C:\CN7c\mt6878-cn7c\re\work\firmware_160SP03\da2_0x1375.bin'
data = open(PATH, 'rb').read()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)

def is_bl_to(addr, target):
    w = struct.unpack_from('<I', data, addr - BASE)[0]
    if (w & 0xFC000000) != 0x94000000:
        return False
    imm = w & 0x03FFFFFF
    if imm & (1 << 25):
        imm -= (1 << 26)
    return addr + (imm << 2) == target

callers = [a for a in range(BASE, BASE + len(data) - 4, 4) if is_bl_to(a, 0x40011d64)]
print("callers of mxmlLoadString:", [hex(c) for c in callers])
for c in callers:
    print(f"\n=== caller {c:#x} ===")
    start = c - 0x50
    off = start - BASE
    for insn in md.disasm(data[off:off + 0x70], start):
        mark = ' <==' if insn.address == c else ''
        print(f"{insn.address:#010x}: {insn.mnemonic:8s} {insn.op_str}{mark}")
