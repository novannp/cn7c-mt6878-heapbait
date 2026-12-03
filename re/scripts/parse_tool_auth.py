#!/usr/bin/env python3
"""Dump GFH-ish fields from MTK BROM auth (.auth) for hw/project match checks."""
import struct
import sys
from pathlib import Path

HW_CN7C = 0x1375


def read_u32_be(b, off):
    return struct.unpack_from(">I", b, off)[0]


def scan_auth(path: Path) -> None:
    data = path.read_bytes()
    print(f"File: {path} ({len(data)} bytes)")
    if data[:3] != b"MMM":
        print("  WARN: missing MMM header")
    # FILE_INFO often at 0x20 region in tool auth builds
    for off in range(0, min(0x200, len(data) - 8), 4):
        w = read_u32_be(data, off)
        if w in (HW_CN7C, 0x1376, 0x1378):
            print(f"  hw_code? 0x{w:04X} @ file+0x{off:X}")
    if HW_CN7C.to_bytes(2, "big") in data:
        print("  contains BE hw 0x1375")
    for needle in (b"cn7c", b"h788", b"CN7C", b"TECNO"):
        i = data.find(needle)
        if i >= 0:
            print(f"  string {needle!r} @ 0x{i:X}")


def main():
    paths = sys.argv[1:] or [
        r"C:\CN7c\mt6878-cn7c\da\candidates\tecno.auth",
        r"C:\CN7c\penumbra\da_candidates\REALME_MT6878.auth",
    ]
    for p in paths:
        scan_auth(Path(p))
        print()


if __name__ == "__main__":
    main()