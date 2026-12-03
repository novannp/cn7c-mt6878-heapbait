#!/usr/bin/env python3
"""Carve ZIP blobs from TFMTool PE and search for CN7c / auth strings."""
import re
import struct
import zipfile
from io import BytesIO
from pathlib import Path

EXE = Path(__file__).resolve().parent / "TFMToolPro_3.7.0.exe"
OUT = Path(__file__).resolve().parent / "pe_carved"


def main():
    data = EXE.read_bytes()
    OUT.mkdir(exist_ok=True)
    hits = []
    i = 0
    while i < len(data) - 4:
        if data[i : i + 2] != b"PK":
            i += 1
            continue
        # try common local header
        if data[i + 2 : i + 4] not in (b"\x03\x04", b"\x05\x06", b"\x07\x08"):
            i += 1
            continue
        for size in (4096, 16384, 65536, 262144, 1048576, 4194304):
            chunk = data[i : i + size]
            try:
                with zipfile.ZipFile(BytesIO(chunk)) as zf:
                    names = zf.namelist()
                    text = b"".join(zf.read(n)[:200000] for n in names[:30])
                    score = sum(
                        1
                        for n in (
                            b"CN7",
                            b"cn7c",
                            b"6878",
                            b"Camon",
                            b"auth_sv",
                            b"FILE_INF",
                            b"MMM\x018",
                        )
                        if n in text
                    )
                    if score or any(
                        x in " ".join(names).lower()
                        for x in ("mtk", "tecno", "model", "auth", "da")
                    ):
                        out_zip = OUT / f"pk_{i:x}_{size}.zip"
                        out_zip.write_bytes(chunk)
                        hits.append((i, size, names[:20], score))
                        print(f"ZIP@0x{i:x} size={size} files={len(names)} score={score}")
                        for n in names[:15]:
                            print(f"  {n}")
            except Exception:
                pass
        i += 1
    print(f"\nCarved {len(hits)} candidate zips -> {OUT}")
    if not hits:
        # brute: search utf-16 Camon
        for m in re.finditer(rb"C\x00a\x00m\x00o\x00n\x00", data):
            print(f"utf16 Camon @ 0x{m.start():x}")


if __name__ == "__main__":
    main()