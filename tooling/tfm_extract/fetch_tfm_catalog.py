#!/usr/bin/env python3
"""Fetch TFMTool supported-models Nuxt payload and scan desktop PE deeper."""
import json
import re
import struct
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent
EXE = ROOT / "TFMToolPro_3.7.0.exe"
OUT_JSON = ROOT / "camon50_tecno_catalog.json"


def fetch_catalog() -> None:
    url = "https://tfmtool.com/supported-models?q=camon+50&brand=tecno"
    html = urllib.request.urlopen(url, timeout=60).read().decode("utf-8", "replace")
    m = re.search(
        r'<script[^>]*id="__NUXT_DATA__"[^>]*>(.*?)</script>',
        html,
        re.S,
    )
    if not m:
        print("No __NUXT_DATA__")
        return
    raw = m.group(1).strip()
    # Nuxt 3 often uses devalue array; still try json
    try:
        data = json.loads(raw)
        OUT_JSON.write_text(json.dumps(data, indent=2)[:500000], encoding="utf-8")
        print(f"Wrote JSON {OUT_JSON} ({len(raw)} bytes raw)")
        text = json.dumps(data)
        for needle in (
            "CN7",
            "cn7",
            "CN5",
            "Ultra",
            "6878",
            "6789",
            "MT6878",
            "h788",
        ):
            if needle.lower() in text.lower():
                print(f"  catalog JSON contains: {needle}")
    except json.JSONDecodeError as e:
        OUT_JSON.with_suffix(".txt").write_text(raw[:200000], encoding="utf-8")
        print(f"Not plain JSON ({e}); wrote {OUT_JSON.with_suffix('.txt')}")

    # Visible SSR names in HTML
    for name in re.findall(r"<h2[^>]*>([^<]+)</h2>", html):
        if "Camon" in name:
            print("H2:", name.strip())


def scan_exe_sections() -> None:
    if not EXE.is_file():
        print("No EXE", EXE)
        return
    data = EXE.read_bytes()
    print(f"\nEXE {EXE.name} {len(data)} bytes")

    # PE section names
    if data[:2] == b"MZ":
        e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
        num_sections = struct.unpack_from("<H", data, e_lfanew + 6)[0]
        opt_hdr_size = struct.unpack_from("<H", data, e_lfanew + 20)[0]
        sec_off = e_lfanew + 24 + opt_hdr_size
        print("PE sections:")
        for i in range(num_sections):
            off = sec_off + i * 40
            name = data[off : off + 8].rstrip(b"\x00").decode("ascii", "replace")
            vsize, rsize = struct.unpack_from("<II", data, off + 8)
            print(f"  {name:8s} vsize=0x{vsize:x} rsize=0x{rsize:x}")

    needles = [
        b"CN7c",
        b"cn7c",
        b"CN7C",
        b"CN5c",
        b"Ultra",
        b"Camon 50",
        b"h788",
        b"cn7c_h788",
        b"MT6878",
        b"6878",
        b"1375",
        b"auth_sv5",
        b"FILE_INF",
        b"api.tfmtool.com",
        b"supported-models",
        b"Camon50",
    ]
    print("\nNeedle hits:")
    for n in needles:
        idx = data.find(n)
        if idx >= 0:
            ctx = data[idx : idx + min(120, len(data) - idx)]
            ctx = re.sub(rb"[^\x20-\x7e]", b".", ctx)
            print(f"  {n!r} @ 0x{idx:x}: {ctx.decode()}")

    # Qt resource / zipped blobs (PK)
    pk = [i for i in range(len(data) - 2) if data[i : i + 2] == b"PK"]
    print(f"\nZIP (PK) signatures inside PE: {len(pk)}")
    for o in pk[:15]:
        print(f"  PK @ 0x{o:x}")

    # UTF-16LE strings (Qt)
    u16_hits = 0
    for m in re.finditer(rb"(?:[\x20-\x7e]\x00){4,40}", data):
        s = m.group().decode("utf-16le", "replace")
        if any(k in s.lower() for k in ("camon", "cn7", "ultra", "6878", "tecno", "auth")):
            print("  u16:", s[:100])
            u16_hits += 1
            if u16_hits > 25:
                break


if __name__ == "__main__":
    fetch_catalog()
    scan_exe_sections()