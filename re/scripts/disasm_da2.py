#!/usr/bin/env python3
"""Disassemble key functions in DA2 TECNO (patched) using capstone."""
import struct
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x40000000

def load(path):
    with open(path, 'rb') as f:
        return f.read()

def disasm_range(data, start_va, length=128):
    """Disassemble a range of bytes."""
    cs = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    cs.detail = True
    off = start_va - BASE
    code = data[off:off+length]
    lines = []
    for insn in cs.disasm(code, start_va):
        lines.append(f"  {insn.address:#010x}: {insn.mnemonic:8s} {insn.op_str}")
    return lines

def find_func_start(data, va):
    """Walk backwards to find function prologue (stp x29, x30, ...)."""
    off = va - BASE
    for i in range(off, max(off-256, 0), -4):
        w = struct.unpack_from('<I', data, i)[0]
        # stp x29, x30, [sp, #-imm]! = A9xx7BFD
        if (w & 0xFFE07FFF) == 0xA9007BFD:
            return BASE + i
    return va

def find_xrefs_to_str(data, string, base=BASE):
    """Find code that references a string address via ADRP+ADD."""
    idx = data.find(string)
    if idx < 0:
        return []
    str_va = base + idx
    page = str_va & ~0xFFF
    page_off = str_va & 0xFFF

    cs = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    cs.detail = True
    refs = []

    # Scan all code for ADRP that targets the right page
    for i in range(0, len(data) - 4, 4):
        w = struct.unpack_from('<I', data, i)[0]
        # ADRP: 1 immlo(2) 10000 immhi(19) Rd(5)
        if (w & 0x9F000000) == 0x90000000:
            rd = w & 0x1F
            immhi = (w >> 5) & 0x7FFFF
            immlo = (w >> 29) & 0x3
            imm = (immhi << 2) | immlo
            if imm & (1 << 20):
                imm -= (1 << 21)
            pc_page = (base + i) & ~0xFFF
            target_page = pc_page + (imm << 12)
            if target_page == page:
                # Check next instruction for ADD with page_off
                if i + 4 < len(data):
                    w2 = struct.unpack_from('<I', data, i+4)[0]
                    # ADD Xd, Xn, #imm12 = 91 00 00 00 + imm
                    if (w2 & 0xFFC00000) == 0x91000000:
                        rn2 = (w2 >> 5) & 0x1F
                        imm12 = (w2 >> 10) & 0xFFF
                        sh = (w2 >> 22) & 1
                        if sh:
                            imm12 <<= 12
                        if rn2 == rd and imm12 == page_off:
                            refs.append(base + i)
    return refs

def main():
    data = load('C:/CN7c/ws_da_analysis/da2_tecno_code.bin')
    print(f"DA2 TECNO code: {len(data)} bytes")
    print()

    # 1. free() — cari via pattern dari handoff
    print("=" * 60)
    print("1. free() primitive (arbitrary write)")
    print("=" * 60)
    # Dari handoff: free = 0x4000c7b4 (lama). Cari di baru.
    # Pattern: cbz x0, ?; ldp x8, x9, [x0, #-0x10]; str x9, [x8, #0x10]
    # Scan for ldp x8, x9, [x0, #-0x10] = bytes yang bener
    cs = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    cs.detail = True
    for i in range(0, len(data) - 4, 4):
        w = struct.unpack_from('<I', data, i)[0]
        code = data[i:i+4]
        for insn in cs.disasm(code, BASE + i):
            if insn.mnemonic == 'ldp' and 'x8, x9, [x0, #-0x10]' in insn.op_str:
                va = BASE + i
                # check prev insn for cbz x0
                if i >= 4:
                    prev = data[i-4:i]
                    for p in cs.disasm(prev, va - 4):
                        if p.mnemonic == 'cbz' and 'x0' in p.op_str:
                            func_start = va - 4
                            print(f"  free() found @ {func_start:#x}")
                            lines = disasm_range(data, func_start, 48)
                            for l in lines:
                                print(l)
                            print()

    # 2. DPC mechanism
    print("=" * 60)
    print("2. DPC callback mechanism")
    print("=" * 60)
    # DPC cb load: ldr x23, [x0, #8] @ 0x4000c128
    dpc_va = 0x4000c128
    # find function start
    func = find_func_start(data, dpc_va - 64)
    print(f"  DPC region (func near {func:#x}):")
    lines = disasm_range(data, dpc_va - 32, 96)
    for l in lines:
        marker = " <-- DPC cb load" if "0x4000c128" in l else ""
        marker = " <-- blr x23 (call cb)" if "blr\tx23" in l.lower() or ("blr" in l and "x23" in l) else marker
        print(l + marker)
    print()

    # 3. HeapBait patch — fp_read_host_file
    print("=" * 60)
    print("3. HeapBait patch (fp_read_host_file / escape filename)")
    print("=" * 60)
    refs = find_xrefs_to_str(data, b'Dest XML file name buffer overflow')
    print(f"  Xrefs to 'Dest XML file name buffer overflow': {len(refs)}")
    for ref in refs:
        func = find_func_start(data, ref)
        print(f"  Ref @ {ref:#x}, func @ {func:#x}")
        lines = disasm_range(data, ref - 16, 64)
        for l in lines:
            print(l)
        print()

    # 4. SLA / lazy registration
    print("=" * 60)
    print("4. SLA lazy registration (SECURITY-SET-FLASH-POLICY)")
    print("=" * 60)
    refs = find_xrefs_to_str(data, b'cmd_security_set_remote_sec_policy')
    print(f"  Xrefs to 'cmd_security_set_remote_sec_policy': {len(refs)}")
    for ref in refs[:3]:
        func = find_func_start(data, ref)
        print(f"  Ref @ {ref:#x}, func @ {func:#x}")
        lines = disasm_range(data, func, 256)
        for l in lines:
            print(l)
        print()

    # 5. Transsion custom SLA
    print("=" * 60)
    print("5. Transsion custom SLA verify")
    print("=" * 60)
    refs = find_xrefs_to_str(data, b'Transsion Customized security_verify')
    print(f"  Xrefs to 'Transsion Customized security_verify': {len(refs)}")
    for ref in refs[:3]:
        func = find_func_start(data, ref)
        print(f"  Ref @ {ref:#x}, func @ {func:#x}")
        lines = disasm_range(data, func, 200)
        for l in lines:
            print(l)
        print()

    # 6. WRITE-PRIVATE-CERT (no policy check)
    print("=" * 60)
    print("6. WRITE-PRIVATE-CERT handler")
    print("=" * 60)
    refs = find_xrefs_to_str(data, b'WRITE-PRIVATE-CERT')
    print(f"  Xrefs to 'WRITE-PRIVATE-CERT': {len(refs)}")
    for ref in refs[:3]:
        print(f"  Ref @ {ref:#x}")
        lines = disasm_range(data, ref - 8, 32)
        for l in lines:
            print(l)
        print()

    # 7. record_history.bin — new in TECNO, possible attack surface
    print("=" * 60)
    print("7. record_history.bin (new feature)")
    print("=" * 60)
    refs = find_xrefs_to_str(data, b'record_history.bin')
    print(f"  Xrefs to 'record_history.bin': {len(refs)}")
    for ref in refs[:3]:
        func = find_func_start(data, ref)
        print(f"  Ref @ {ref:#x}, func @ {func:#x}")
        lines = disasm_range(data, func, 128)
        for l in lines:
            print(l)
        print()

if __name__ == '__main__':
    main()
