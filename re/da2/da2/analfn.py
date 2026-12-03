"""ARM64 function analysis: prologue detection + linear disassembly."""
import struct
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN
from capstone.arm64_const import *

BASE = 0x40000000

def load(path='da2_code.bin'):
    return open(path, 'rb').read()

def read_u32(data, off):
    if off < 0 or off + 4 > len(data):
        return None
    return struct.unpack_from('<I', data, off)[0]

def find_function_start(data, off):
    """Replicate penumbra find_function_start (Aarch64)."""
    MASK = 0xFFC07FFF; PATTERN = 0xA9807BFD
    MASK_FB = 0xFFC003FF; PATTERN_FB = 0xA9007BFD
    LIMIT = 0x5000
    end = max(0, off - LIMIT)
    for o in range(off, end - 1, -4):
        instr = read_u32(data, o)
        if instr is None:
            continue
        if o >= 4:
            prev = read_u32(data, o - 4)
            if prev in (0xD503233F, 0xD503237F):
                return o - 4
            if (prev & 0xFFC003FF) == 0xD10003FF and (instr & MASK_FB) == (PATTERN_FB & MASK_FB):
                return o - 4
        if (instr & MASK) == PATTERN:
            return o
    return None

def disasm_range(data, start_off, end_off):
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    return list(md.disasm(data[start_off:end_off], BASE + start_off))

def function_end(data, start_off):
    """Linear scan until RET or next function prologue (bounded)."""
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    insns = []
    o = start_off
    maxlen = len(data)
    # scan up to 0x4000 bytes
    for i in md.disasm(data[o:o+0x4000], BASE + o):
        insns.append(i)
        if i.id in (ARM64_INS_RET,):
            return insns
        # stop if we hit another function prologue (stp x29,x30) after a ret-like boundary
    return insns

if __name__ == '__main__':
    import sys
    data = load()
    addr = int(sys.argv[1], 16)
    off = addr - BASE
    fs = find_function_start(data, off)
    print('func_start at', hex(fs) if fs is not None else None)
    if fs is not None:
        insns = function_end(data, fs)
        for i in insns:
            print('%08x  %-8s %s' % (i.address, i.mnemonic, i.op_str))