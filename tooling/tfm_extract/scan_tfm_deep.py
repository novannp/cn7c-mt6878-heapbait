#!/usr/bin/env python3
import re
import struct
from pathlib import Path

EXE = Path(__file__).resolve().parent / "TFMToolPro_3.7.0.exe"


def main():
    data = EXE.read_bytes()
    # Interesting URL / host strings
    for m in re.finditer(rb"https?://[\x21-\x7e]{8,200}", data):
        u = m.group().decode("ascii", "replace")
        if any(
            k in u.lower()
            for k in ("tfm", "auth", "mtk", "tran", "tecno", "api", "download", "da")
        ):
            print("URL:", u[:200])

    for needle in (
        b"tfmtool.com",
        b"api.tfmtool",
        b"CN7",
        b"cn7",
        b"h788",
        b"CN5c",
        b"Camon 50",
        b"MT6878",
        b"6878",
        b"auth_sv",
        b"tran_auth",
        b"Heapbait",
        b"Multiple Server DA",
        b"V3(Auth)",
    ):
        idx = data.find(needle)
        while idx >= 0:
            ctx = data[max(0, idx - 40) : idx + len(needle) + 80]
            ctx = re.sub(rb"[^\x20-\x7e]", b".", ctx)
            print(f"HIT {needle!r} @ 0x{idx:x}: {ctx.decode('ascii','replace')}")
            idx = data.find(needle, idx + 1)

    dumps = Path(__file__).resolve().parent / "auth_dumps"
    for p in sorted(dumps.glob("*.bin")):
        d = p.read_bytes()
        print(f"\n{p.name} first 64 bytes:")
        for off in range(0, min(64, len(d)), 4):
            print(f"  +0x{off:02x}: 0x{struct.unpack_from('>I', d, off)[0]:08x}")


if __name__ == "__main__":
    main()