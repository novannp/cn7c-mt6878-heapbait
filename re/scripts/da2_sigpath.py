#!/usr/bin/env python3
"""Dump DA2 sig/verified and download-prep functions."""
import struct
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x40000000
PATH = r'C:\CN7c\mt6878-cn7c\re\work\firmware_160SP03\da2_0x1375.bin'
data = open(PATH, 'rb').read()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)

def dump(va, length, title):
    print(f"\n===== {title} @ {va:#x} len {length:#x} =====")
    off = va - BASE
    for insn in md.disasm(data[off:off + length], va):
        print(f"{insn.address:#010x}: {insn.mnemonic:8s} {insn.op_str}")

def refs_to(va):
    page = va & ~0xFFF
    off = va & 0xFFF
    out = []
    for i in range(0, len(data) - 8, 4):
        w = struct.unpack_from('<I', data, i)[0]
        if (w & 0x9F000000) != 0x90000000:
            continue
        rd = w & 0x1F
        imm = (((w >> 5) & 0x7FFFF) << 2) | ((w >> 29) & 3)
        if imm & (1 << 20):
            imm -= 1 << 21
        if ((BASE + i) & ~0xFFF) + (imm << 12) != page:
            continue
        w2 = struct.unpack_from('<I', data, i + 4)[0]
        if (w2 & 0xFFC00000) != 0x91000000:
            continue
        imm12 = (w2 >> 10) & 0xFFF
        if (w2 >> 22) & 1:
            imm12 <<= 12
        if ((w2 >> 5) & 0x1F) == rd and imm12 == off:
            out.append(BASE + i)
    return out

dump(0x4003A820, 0x220, "EXISTS branch helper")
dump(0x40035C1C, 0x260, "sig/verified verify")
dump(0x400359C8, 0x300, "download prep / with file")

for s in [b'hash_binding', b'img_auth_required', b'sec_get_verified',
          b'Download [', b'initial_chksum_info', b'Invalid parameters']:
    i = data.find(s)
    print(f"\nstr {s!r} @ {BASE+i:#x}" if i >= 0 else f"\nstr {s!r} not found")
