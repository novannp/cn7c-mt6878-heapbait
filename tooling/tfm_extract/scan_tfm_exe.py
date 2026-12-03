#!/usr/bin/env python3
"""Scan TFMToolPro PE for embedded .auth (MMM) and CN7c-related strings."""
import re
import struct
import sys
from pathlib import Path

EXE = Path(__file__).resolve().parent / "TFMToolPro_3.7.0.exe"
OUT = Path(__file__).resolve().parent / "auth_dumps"
HW_CN7C = 0x1375


def u32be(b, off):
    return struct.unpack_from(">I", b, off)[0]


def scan_mmm(data: bytes) -> list[int]:
    return [i for i in range(len(data) - 3) if data[i : i + 3] == b"MMM"]


def guess_auth_size(data: bytes, off: int, next_off: int | None) -> int:
    # Tool auth files are often 2200–2400 B; cap by next marker or 8 KiB.
    cap = 8192
    if next_off is not None:
        cap = min(cap, next_off - off)
    for size in (2272, 2256, 2304, 2400, 2048, 4096):
        if off + size <= len(data):
            return size
    return min(cap, len(data) - off)


def main() -> int:
    data = EXE.read_bytes()
    print(f"File: {EXE} ({len(data)} bytes)")
    offs = scan_mmm(data)
    print(f"MMM markers: {len(offs)}")
    OUT.mkdir(exist_ok=True)

    for i, o in enumerate(offs):
        nxt = offs[i + 1] if i + 1 < len(offs) else None
        size = guess_auth_size(data, o, nxt)
        chunk = data[o : o + size]
        hw_hits = []
        for rel in range(0, min(0x100, len(chunk) - 4), 4):
            w = u32be(chunk, rel)
            if w in (HW_CN7C, 0x1376, 0x1378, 0x6878):
                hw_hits.append((rel, w))
        out_path = OUT / f"mmm_{i:02d}_off_{o:x}.bin"
        out_path.write_bytes(chunk)
        print(
            f"  [{i}] off=0x{o:x} dump={size}B -> {out_path.name} hw_hits={hw_hits!r}"
        )

    needles = [
        b"CN7c",
        b"cn7c",
        b"CN7C",
        b"CN5c",
        b"h788",
        b"6878",
        b"MT6878",
        b"auth_sv",
        b".auth",
        b"1375",
        b"tran_auth",
        b"Heapbait",
        b"CN5",
    ]
    print("\nNeedle counts:")
    for n in needles:
        c = data.count(n)
        if c:
            print(f"  {n!r}: {c}")

    print("\nTecno / MTK string samples:")
    for pat in (rb"Tecno[\x20-\x7e]{0,100}", rb"MT68[0-9]{2,4}[\x20-\x7e]{0,60}", rb"CN[0-9][a-z]"):
        for m in re.finditer(pat, data):
            s = m.group().decode("ascii", "replace")
            if "cn7" in s.lower() or "6878" in s.lower() or "CN5" in s:
                print(f"  {s[:120]}")
            if pat.pattern.startswith(b"CN"):
                print(f"  {s[:80]}")
                break

    return 0


if __name__ == "__main__":
    sys.exit(main())