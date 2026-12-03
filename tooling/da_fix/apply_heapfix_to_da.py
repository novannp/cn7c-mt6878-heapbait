#!/usr/bin/env python3
"""
Patch DA_BR stock 142SP10: skip heap_free merge-prev @ DA2 VA 0x4000C884.
Verifikasi: tooling/da_fix/verify_heapfix.py (decomp L37-L47 vs disasm live).
Perbarui hash DA2 di DA1 (V6, sama seperti penumbra patch_da1).
"""
from __future__ import annotations

import hashlib
import struct
import sys
from pathlib import Path

MERGE_PREV_CBZ = bytes([0xAA, 0x01, 0x00, 0xB4])
SKIP_BRANCH = bytes([0x0D, 0x00, 0x00, 0x14])
VA = 0x4000_C884
DA2_ADDR = 0x4000_0000
DA1_ADDR = 0x0200_0000
HDR = 0x6C
ENTRY = 0xDC


def parse_regions(blob: bytes) -> list[dict]:
    count = struct.unpack_from("<I", blob, 0x68)[0]
    regions = []
    for i in range(count):
        base = HDR + i * ENTRY
        rc = struct.unpack_from("<H", blob, base + 18)[0]
        reg_base = base + 20
        for j in range(rc):
            ro = reg_base + j * 20
            buf, length, addr, _rl, sig = struct.unpack_from("<5I", blob, ro)
            code_len = length - sig
            regions.append(
                {
                    "buf": buf,
                    "length": length,
                    "addr": addr,
                    "sig": sig,
                    "code_len": code_len,
                    "code_end": buf + code_len,
                }
            )
    return regions


def hash_da2(data: bytes, hash_type: str) -> bytes:
    if hash_type == "md5":
        return hashlib.md5(data).digest()
    if hash_type == "sha1":
        return hashlib.sha1(data).digest()
    return hashlib.sha256(data).digest()


def detect_hash_type(existing: bytes) -> str:
    slot = existing[:48]
    if slot[16:24] == b"\x00" * 8 and slot[:16] != b"\x00" * 16:
        return "md5"
    if slot[20:28] == b"\x00" * 8 and any(slot[:20]):
        return "sha1"
    return "sha256"


def patch_da_br(blob: bytearray) -> None:
    regions = parse_regions(bytes(blob))
    da1 = next((r for r in regions if r["addr"] == DA1_ADDR), None)
    da2 = next((r for r in regions if r["addr"] == DA2_ADDR), None)
    if da2 is None:
        raise SystemExit("DA2 @ 0x40000000 tidak ditemukan")
    off = VA - DA2_ADDR
    patch_at = da2["buf"] + off
    if blob[patch_at : patch_at + 4] != MERGE_PREV_CBZ:
        got = blob[patch_at : patch_at + 4].hex()
        raise SystemExit(f"DA2+0x{off:X}: expected cbz {MERGE_PREV_CBZ.hex()}, got {got}")
    blob[patch_at : patch_at + 4] = SKIP_BRANCH

    if da1 is None:
        print("WARN: DA1 tidak ditemukan — hash DA2 tidak diperbarui")
        return

    hash_off = da1["code_end"] - (0x30 + da1["buf"])
    if hash_off < 0 or hash_off + 32 > da1["code_len"]:
        raise SystemExit(f"hash offset DA1 tidak valid: 0x{hash_off:X}")

    old_hash = bytes(blob[da1["buf"] + hash_off : da1["buf"] + hash_off + 48])
    htype = detect_hash_type(old_hash)
    da2_code = bytes(blob[da2["buf"] : da2["code_end"]])
    digest = hash_da2(da2_code, htype)

    start = da1["buf"] + hash_off
    # nolkan slot, tulis digest, padding nol
    blob[start : start + 48] = b"\x00" * 48
    blob[start : start + len(digest)] = digest
    print(f"DA1 hash ({htype}) di file+0x{start:X} diperbarui untuk DA2 len=0x{len(da2_code):X}")


def main() -> None:
    if len(sys.argv) not in (2, 3):
        print(f"usage: {sys.argv[0]} <DA_BR_stock.bin> [DA_BR_heapfix.bin]", file=sys.stderr)
        sys.exit(2)
    src = Path(sys.argv[1])
    dst = Path(sys.argv[2]) if len(sys.argv) == 3 else src.parent / "DA_BR_heapfix.bin"
    blob = bytearray(src.read_bytes())
    patch_da_br(blob)
    dst.write_bytes(blob)
    print(f"OK -> {dst}")


if __name__ == "__main__":
    main()