"""Format-string sink audit v2: proper backward register trace to classify fmt (x0)."""
import struct
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN, CS_MODE_LITTLE_ENDIAN as LE
from capstone.arm64_const import *

BASE = 0x40000000

def load(path='da2_code.bin'):
    return open(path, 'rb').read()

data = load()

def read_u32(off):
    if off < 0 or off + 4 > len(data):
        return None
    return struct.unpack_from('<I', data, off)[0]

def decode_bl(instr, pc):
    if (instr & 0xFC000000) != 0x94000000:
        return None
    off = instr & 0x03FFFFFF
    if off & 0x02000000:
        off -= 0x04000000
    return pc + off * 4

SINKS = {0x4000a060: 'log', 0x4000b6f4: 'errlog', 0x40013ae8: 'mxml_err', 0x4000ebe8: 'vsnprintf'}

# full instruction list with skipdata
md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
md.detail = True
md.skipdata = True
insns = list(md.disasm(data, BASE))
# build addr -> index map
by_addr = {}
for i, ins in enumerate(insns):
    by_addr[ins.address] = i

print('total insns (skipdata):', len(insns))

# find BL to sinks via raw scan
calls = []
for off in range(0, len(data), 4):
    instr = read_u32(off)
    if instr is None:
        continue
    tgt = decode_bl(instr, BASE + off)
    if tgt in SINKS:
        calls.append((BASE + off, tgt))

print('BL calls to sinks:', len(calls))

def trace_reg_value(reg, start_idx, depth=25):
    """Backward trace: return ('const', string) or ('var', desc) for a register value at start_idx."""
    idx = start_idx
    cur_reg = reg
    for _ in range(depth):
        if idx <= 0:
            return ('var', 'unknown(end)')
        idx -= 1
        ins = insns[idx]
        # ADRP xd, page -> if xd == cur_reg, record page (need following ADD)
        if ins.id == ARM64_INS_ADRP and ins.operands[0].reg == cur_reg:
            page = ins.operands[1].imm
            # look forward for ADD cur_reg, cur_reg, #imm
            for k in range(idx+1, min(idx+8, len(insns))):
                q = insns[k]
                if q.id == ARM64_INS_ADD and len(q.operands)==3 and q.operands[0].reg==cur_reg and q.operands[1].reg==cur_reg and q.operands[2].type==2:
                    full = page + q.operands[2].imm
                    o = full - BASE
                    if 0 <= o < len(data):
                        s = data[o:o+40].split(b'\x00')[0]
                        return ('const', repr(s.decode('latin1')))
            return ('var', 'adrp no add (reg%d)' % cur_reg)
        # ADD xd, xn, #imm -> xd = xn + const (string from base)
        if ins.id == ARM64_INS_ADD and len(ins.operands)==3 and ins.operands[0].type==1 and ins.operands[0].reg==cur_reg and ins.operands[2].type==2:
            # could be a string pointer computed from a base reg; trace base
            base_reg = ins.operands[1].reg
            if base_reg == cur_reg:
                continue  # adrp+add pattern handled above
            # recurse trace base reg
            r = trace_reg_value(base_reg, idx, depth-1)
            if r[0] == 'const':
                # add imm to the const? approximate: report
                return ('const-ish', r[1] + ' + 0x%x' % ins.operands[2].imm)
            return ('var', 'add from %s' % r[1])
        # MOV xd, xn -> cur_reg = xn
        if ins.id == ARM64_INS_MOV and ins.operands[0].type==1 and ins.operands[0].reg==cur_reg and ins.operands[1].type==1:
            cur_reg = ins.operands[1].reg
            continue
        # LDR xd, [..] -> variable (loaded from memory)
        if ins.id == ARM64_INS_LDR and ins.operands[0].type==1 and ins.operands[0].reg==cur_reg:
            return ('var', 'ldr from mem')
        # LDR literal xd -> variable (could be literal pool, but treat as var)
        # BLR result in x0 -> variable
        if ins.id == ARM64_INS_BL or ins.id == ARM64_INS_BLR:
            if cur_reg == 218:  # x0 = call return
                return ('var', 'call return into x0')
        # if a call happened and cur_reg is x0, the value came from the call
        # (covered above). Other registers: continue
    return ('var', 'unknown(depth)')

for addr, tgt in calls:
    if addr not in by_addr:
        continue
    idx = by_addr[addr]
    # the fmt is x0 (reg 218) right before the call
    src = trace_reg_value(218, idx)
    kind = src[0]
    flag = ''
    if kind != 'const':
        flag = '  <== REVIEW'
    print('%#x  %-9s  %-10s %s%s' % (addr, SINKS[tgt], kind, src[1] if len(src)>1 else '', flag))