#!/usr/bin/env python3
"""
Verifikasi patch CN7C heapfix (alur OpenCode: decomp + disasm live 142SP10).

Sumber:
  - live DA2: re/work/firmware_160SP03/da2_0x1375.bin (0x719F8)
  - decomp:   re/da2/da2/ghidra/decomp_0x4000C7CC.c
  - fault:    PC 0x4000C888 ldr [prev+0x10] (merge-prev size read)
"""
from __future__ import annotations

import sys
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN

ROOT = Path(__file__).resolve().parents[2]
LIVE_DA2 = ROOT / "re" / "work" / "firmware_160SP03" / "da2_0x1375.bin"
DECOMP = ROOT / "re" / "da2" / "da2" / "ghidra" / "decomp_0x4000C7CC.c"
STOCK_DA = Path(
    r"C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin"
)

BASE = 0x4000_0000
VA_MERGE = 0x4000_C884
VA_CRASH = 0x4000_C888
VA_MERGE_NEXT = 0x4000_C8B8

MERGE_PREV_CBZ = bytes([0xAA, 0x01, 0x00, 0xB4])
SKIP_BRANCH = bytes([0x0D, 0x00, 0x00, 0x14])


def extract_da2_from_br(path: Path) -> bytes:
    import struct

    blob = path.read_bytes()
    count = struct.unpack_from("<I", blob, 0x68)[0]
    for i in range(count):
        base = 0x6C + i * 0xDC
        for j in range(struct.unpack_from("<H", blob, base + 18)[0]):
            ro = base + 20 + j * 20
            buf, length, addr, _rl, sig = struct.unpack_from("<5I", blob, ro)
            if addr == BASE:
                return bytes(blob[buf : buf + length - sig])
    raise SystemExit(f"DA2 tidak ada di {path}")


def disasm_range(data: bytes, start: int, end: int) -> list[str]:
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    lines = []
    for insn in md.disasm(data[start:end], BASE + start):
        mark = ""
        if insn.address == VA_CRASH:
            mark = "  ; <-- fault FAR 0x1400... (baca prev->size)"
        if insn.address == VA_MERGE:
            mark = "  ; <-- patch: cbz -> b (skip merge-prev)"
        if insn.address == VA_MERGE_NEXT:
            mark = "  ; <-- merge-next / lanjut aman"
        lines.append(f"0x{insn.address:X}: {insn.mnemonic:8s} {insn.op_str}{mark}")
    return lines


def map_decomp() -> str:
    text = DECOMP.read_text(encoding="utf-8", errors="replace")
    # baris merge-prev di decomp (plVar5 = prev free block)
    snippet = []
    for i, line in enumerate(text.splitlines(), 1):
        if 35 <= i <= 48:
            snippet.append(f"  L{i:02d}: {line}")
    return "\n".join(snippet)


def main() -> int:
    live = LIVE_DA2.read_bytes() if LIVE_DA2.is_file() else extract_da2_from_br(STOCK_DA)
    off = VA_MERGE - BASE
    if live[off : off + 4] != MERGE_PREV_CBZ:
        print(f"FAIL: live+0x{off:X} = {live[off:off+4].hex()}, expect {MERGE_PREV_CBZ.hex()}")
        return 1

    patched = bytearray(live)
    patched[off : off + 4] = SKIP_BRANCH

    print("=== decomp FUN_4000c7cc (merge-prev block) ===")
    print(map_decomp())
    print()
    print("=== disasm SEBELUM patch (0xC870..0xC8D0) ===")
    for line in disasm_range(live, 0xC870, 0xC8D4):
        print(line)
    print()
    print("=== disasm SESUDAH patch ===")
    for line in disasm_range(patched, 0xC870, 0xC8D4):
        print(line)

    # branch target check
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    insns = list(md.disasm(bytes(patched[off : off + 4]), VA_MERGE))
    if not insns or insns[0].mnemonic != "b":
        print("FAIL: patch bukan unconditional branch")
        return 1
    # capstone prints target in op_str
    if "0x4000c8b8" not in insns[0].op_str.lower():
        print(f"FAIL: branch target salah: {insns[0].op_str}")
        return 1

    print()
    print("OK: patch tepat sasaran — lewati blok decomp L37-L47 (prev coalescing).")
    print("     Crash insn 0x4000C888 tidak dieksekusi.")
    print(f"     live DA2 len=0x{len(live):X}")
    return 0


if __name__ == "__main__":
    sys.exit(main())