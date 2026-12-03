"""Exact replication of penumbra Aarch64Analyzer string-xref logic (raw bytes)."""
import struct
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN

BASE = 0x40000000

def load(path='da2_code.bin'):
    return open(path, 'rb').read()

def read_u32(data, off):
    if off < 0 or off + 4 > len(data):
        return None
    return struct.unpack_from('<I', data, off)[0]

def decode_adrp(instr, pc):
    if (instr & 0x9F000000) != 0x90000000:
        return None
    rd = instr & 0x1F
    immlo = (instr >> 29) & 0x3
    immhi = (instr >> 5) & 0x7FFFF
    imm = (immhi << 2) | immlo
    if imm & 0x100000:
        imm -= 0x200000
    page = pc & ~0xFFF
    return (page + (imm << 12), rd)

def decode_add_imm(instr):
    if (instr & 0xFF000000) != 0x91000000:
        return None
    rn = (instr >> 5) & 0x1F
    rd = instr & 0x1F
    imm12 = (instr >> 10) & 0xFFF
    shift = (instr >> 22) & 1
    imm = (imm12 << 12) if shift else imm12
    return (rn, rd, imm)

def find_string_xref(data, s):
    off = data.find(s.encode())
    if off == -1:
        return None
    va = BASE + off
    page = va & ~0xFFF
    for off in range(0, len(data), 4):
        instr = read_u32(data, off)
        if instr is None:
            continue
        pc = BASE + off
        dec = decode_adrp(instr, pc)
        if dec is None:
            continue
        adrp_page, reg = dec
        if adrp_page != page:
            continue
        # find matching ADD within 64 bytes
        for off2 in range(off + 4, off + 64, 4):
            instr2 = read_u32(data, off2)
            if instr2 is None:
                continue
            d = decode_add_imm(instr2)
            if d is None:
                continue
            rn, _rd, imm = d
            if rn == reg and (va & ~0xFFF) + imm == va:
                return off2  # return the ADD offset (matches penumbra)
    return None

def strings_map(data, minlen=4):
    import re
    out = {}
    for m in re.finditer(rb'[\x20-\x7e]{%d,}' % minlen, data):
        out.setdefault(m.group().decode(), []).append(m.start())
    return out

if __name__ == '__main__':
    data = load()
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    insns = list(md.disasm(data, BASE))
    # build address -> insn map
    for s in ['Download host file', 'da/command', 'CMD:WRITE-PRIVATE-CERT',
              'MXML_ELEMENT', 'Required XML node path not found. Check command string.',
              'cmd_set_cert_file', 'cmd_set_dui_cert_file', 'Dest XML file name buffer overflow']:
        x = find_string_xref(data, s)
        print('%-55s -> xref ADD at %s' % (repr(s), hex(x) if x is not None else None))