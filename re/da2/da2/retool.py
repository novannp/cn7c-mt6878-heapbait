"""ARM64 RE toolkit for DA2 blob (capstone-based)."""
import re, sys
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN, CS_MODE_ARM
from capstone.arm64_const import *

BASE = 0x40000000

def load(path='da2_code.bin'):
    return open(path, 'rb').read()

def va(off):
    return BASE + off

def off(addr):
    return addr - BASE

def disasm(data, base=BASE):
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    insns = []
    for i in md.disasm(data, base):
        insns.append(i)
    return insns, md

def addr_of_insn_operand(insn, reg_map):
    """Compute ADRP+ADD or ADRP+LDR target address for a given reg."""
    # returns (reg, addr) if insn is ADRP
    if insn.id == ARM64_INS_ADRP:
        reg = insn.operands[0].reg
        imm = insn.operands[1].imm  # page offset, already signed
        page = (insn.address & ~0xFFF) + imm
        return reg, page
    return None, None

def find_xrefs(data, target_addrs, window=8):
    """Find ADRP instructions whose page+low12 (from following ADD/LDR) hits target_addrs."""
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    insns = list(md.disasm(data, BASE))
    targets = set(target_addrs)
    hits = []
    for idx, insn in enumerate(insns):
        if insn.id != ARM64_INS_ADRP:
            continue
        reg = insn.operands[0].reg
        page = insn.operands[1].imm  # capstone resolves ADRP imm to absolute page address
        # look ahead for ADD reg,reg,#imm or LDR/ADD with same reg
        for j in range(idx+1, min(idx+1+window, len(insns))):
            nxt = insns[j]
            # ADD Xd, Xn, #imm  -> Xd = Xn + imm
            if nxt.id == ARM64_INS_ADD:
                ops = nxt.operands
                if len(ops) == 3 and ops[1].type == 1 and ops[1].reg == reg and ops[2].type == 2:
                    full = page + ops[2].imm
                    if full in targets:
                        hits.append((insn.address, reg, full))
                    break
            # LDR Xd, [Xn, #imm] -> read from Xn+imm
            elif nxt.id == ARM64_INS_LDR:
                ops = nxt.operands
                if len(ops) == 2 and ops[1].type == 3:  # mem
                    mem = ops[1].mem
                    if mem.base == reg and mem.disp is not None:
                        full = page + mem.disp
                        if full in targets:
                            hits.append((insn.address, reg, full))
                        break
            # stop scanning if reg got clobbered by another ADRP/other write
            if nxt.id == ARM64_INS_ADRP and nxt.operands[0].reg == reg:
                break
    return hits

def get_strings(data, minlen=4):
    strs = []
    for m in re.finditer(rb'[\x20-\x7e]{%d,}' % minlen, data):
        strs.append((m.start(), m.group().decode()))
    return strs

if __name__ == '__main__':
    data = load()
    # CLI: python retool.py xref <va1> <va2> ...
    if len(sys.argv) >= 3 and sys.argv[1] == 'xref':
        targets = [int(x, 16) for x in sys.argv[2:]]
        for a, r, full in find_xrefs(data, targets):
            print('ADRP at %#x -> %#x' % (a, full))