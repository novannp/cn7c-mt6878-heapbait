#!/usr/bin/env python3
"""Extract DA2 command registration table: name -> handler."""
import struct
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x40000000
PATH = r'C:\CN7c\mt6878-cn7c\re\work\firmware_160SP03\da2_0x1375.bin'
data = open(PATH, 'rb').read()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)


def cstr(va):
    if not (BASE <= va < BASE + len(data)):
        return None
    off = va - BASE
    end = data.find(b'\x00', off)
    if end < 0:
        return None
    try:
        return data[off:end].decode('ascii')
    except Exception:
        return None


def adrp_target(insn):
    # insn.operands[1].imm is already absolute page for capstone 5
    try:
        return insn.operands[1].imm
    except Exception:
        return None


start = 0x40002DA8
off = start - BASE
regs = {}
entries = []
for insn in md.disasm(data[off:off + 0x400], start):
    m = insn.mnemonic
    ops = insn.op_str
    if m == 'adrp':
        # adrp xN, #imm
        parts = ops.split(',')
        reg = parts[0].strip()
        imm = int(parts[1].strip().replace('#', ''), 0)
        regs[reg] = imm & ~0xFFF
    elif m == 'add':
        parts = [p.strip() for p in ops.split(',')]
        if len(parts) == 3:
            dst, src, imm = parts
            if src in regs:
                try:
                    regs[dst] = regs[src] + int(imm.replace('#', ''), 0)
                except Exception:
                    pass
    elif m == 'mov' and len(ops.split(',')) == 2:
        dst, src = [p.strip() for p in ops.split(',')]
        if src in regs:
            regs[dst] = regs[src]
    elif m == 'bl':
        try:
            target = int(ops.replace('#', ''), 0)
        except Exception:
            continue
        if target == 0x4000BB30:
            name = cstr(regs.get('x0', 0))
            handler = regs.get('x2', 0)
            entries.append((name, handler))
            print(f"{name!r:45s} -> {handler:#x}" if name else f"<bad {regs.get('x0',0):#x}> -> {handler:#x}")

print("\nHandlers that call file_sys_op 0x400368e8:")
callers = [0x40003AF4, 0x40003B50, 0x4000439C, 0x4000443C, 0x400047A0,
           0x40006188, 0x40006234, 0x400067C8, 0x40006E5C,
           0x40007138, 0x400071E4, 0x400072E0]
for name, h in entries:
    if h is None:
        continue
    # find nearest caller within 0x600 bytes after handler start
    within = [c for c in callers if h <= c < h + 0x800]
    if within:
        print(f"  {name!r} handler {h:#x}: callers {[hex(c) for c in within]}")
