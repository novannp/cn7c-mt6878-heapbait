#!/usr/bin/env python3
"""Locate WRITE-PARTITION / source_file handling in live DA2 (base 0x40000000)."""
import struct
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x40000000
PATH = r'C:\CN7c\mt6878-cn7c\re\work\firmware_160SP03\da2_0x1375.bin'
data = open(PATH, 'rb').read()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)

def find_str(s):
    out, i = [], 0
    while True:
        i = data.find(s, i)
        if i < 0:
            return out
        out.append(BASE + i)
        i += 1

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
        pc_page = (BASE + i) & ~0xFFF
        if pc_page + (imm << 12) != page:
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

def dis(va, before=0x40, after=0xC0):
    start = va - before
    off = start - BASE
    print(f"--- disasm {start:#x} .. {va+after:#x} ---")
    for insn in md.disasm(data[off:off + before + after], start):
        mark = ' <==' if insn.address == va else ''
        print(f"  {insn.address:#010x}: {insn.mnemonic:8s} {insn.op_str}{mark}")

for s in [b'source_file', b'pre_erase', b'Download [', b'with file:',
          b'Invalid parameters, src xml file name', b'get verified image name failed',
          b'.sig', b'EXISTS', b'\x00null\x00']:
    vas = find_str(s)
    print(f"\n=== {s!r} -> {[hex(v) for v in vas]}")
    for va in vas[:4]:
        refs = adrp_add_xrefs(va)
        print(f"  xrefs({va:#x}): {[hex(r) for r in refs]}")
        for r in refs[:4]:
            dis(r, 0x20, 0x60)

print("\n\n=== WRITE-PARTITION handler 0x4000367c ===")
dis(0x4000367C, 0x20, 0x400)
