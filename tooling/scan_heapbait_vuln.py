#!/usr/bin/env python3
"""Mirror penumbra HeapBait::is_vulnerable on DA2 code (hacc layout)."""
from __future__ import annotations

import struct
from pathlib import Path

TARGET_HW = 0x1375
DA_HDR_SIZE = 108  # DaHeader in hacc
ENTRY_V4_SIZE = 220  # DaEntryHeaderV4

PATTERNS = {
    "arm32_usb_fix": bytes.fromhex("010050E10100A0210A10A0E17C008DE5"),
    "arm64_fix_a": bytes.fromhex("E1F30291E8BF00B9"),
    "arm64_fix_b": bytes.fromhex("0831941AE82F00B9"),
    "xml_overflow_str": b"Dest XML file name buffer overflow",
}


def is_vulnerable(data: bytes) -> tuple[bool, str | None]:
    for name, pat in PATTERNS.items():
        if data.find(pat) >= 0:
            return False, name
    return True, None


def da2_slices(blob: bytes) -> list[tuple[int, bytes]]:
    """Return (hw_code, da2_code) per entry — same slice as hacc DaEntry::da2_code()."""
    if blob[:18] != b"MTK_DOWNLOAD_AGENT":
        return []
    if len(blob) < DA_HDR_SIZE:
        return []
    ver = struct.unpack_from("<I", blob, 96)[0]
    da_count = struct.unpack_from("<I", blob, 104)[0]
    off = DA_HDR_SIZE
    out: list[tuple[int, bytes]] = []
    for _ in range(da_count):
        if ver == 4:
            if off + ENTRY_V4_SIZE > len(blob):
                break
            hw = struct.unpack_from("<H", blob, off + 2)[0]
            rc = struct.unpack_from("<H", blob, off + 18)[0]
            reg_base = off + 20
        elif ver == 3:
            ENTRY_V3_SIZE = 216
            if off + ENTRY_V3_SIZE > len(blob):
                break
            hw = struct.unpack_from("<H", blob, off + 2)[0]
            rc = struct.unpack_from("<H", blob, off + 14)[0]
            reg_base = off + 16
        else:
            break
        if rc < 2:
            off += ENTRY_V4_SIZE if ver == 4 else 216
            continue
        da2_idx = 1 if rc == 2 else 2
        ro = reg_base + da2_idx * 20
        o, length, _addr, _rl, sig = struct.unpack_from("<5I", blob, ro)
        code_end = o + length - sig
        if code_end > len(blob) or o >= len(blob):
            off += ENTRY_V4_SIZE if ver == 4 else 216
            continue
        out.append((hw, blob[o:code_end]))
        off += ENTRY_V4_SIZE if ver == 4 else 216
    return out


def main() -> None:
    hub = Path(__file__).resolve().parents[1] / "da"
    da_files = sorted((hub / "stock").glob("DA_BR*.bin")) + sorted(
        (hub / "candidates").glob("DA_BR*.bin")
    )
  # dumps are raw DA2 slices — scan whole file as da2_code
    dumps = list((hub / "dumps").glob("da2_*.bin"))

    print("=== DA_BR entries (hw 0x1375 / semua) — scan pada da2_code() ===\n")
    for f in da_files:
        blob = f.read_bytes()
        entries = da2_slices(blob)
        if not entries:
            vuln, hit = is_vulnerable(blob)
            print(f"{f.name}: PARSE FAIL — fallback full-file: vuln={vuln} hit={hit}")
            continue
        i = blob.find(b"MTK_DA_v6")
        bdate = ""
        if i >= 0:
            bdate = blob[i : i + 32].split(b"\x00")[0].decode("ascii", "replace")
        for hw, da2 in entries:
            vuln, hit = is_vulnerable(da2)
            tag = "YES" if vuln else "NO"
            mark = " <-- MT6878" if hw == TARGET_HW else ""
            print(f"{f.name}  hw=0x{hw:04X}  da2=0x{len(da2):X}  vulnerable={tag}  hit={hit or '-'}{mark}")
        if bdate:
            print(f"  build: {bdate}")
        print()

    print("=== Raw DA2 dumps (seluruh file = da2_code) ===\n")
    for f in dumps:
        data = f.read_bytes()
        vuln, hit = is_vulnerable(data)
        print(f"{f.name}: vulnerable={'YES' if vuln else 'NO'}  hit={hit or '-'}")


if __name__ == "__main__":
    main()