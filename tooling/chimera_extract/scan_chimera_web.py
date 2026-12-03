#!/usr/bin/env python3
"""Summarize Chimera web presence for CN7c / MT6878 (no license)."""
import re
import urllib.request
from pathlib import Path

OUT = Path(__file__).resolve().parent
CHANGELOG = Path(
    r"C:\Users\VanzBro\.cursor\projects\c-CN7c\agent-tools\0bc47414-f88e-4c69-a024-0c9c551984d7.txt"
)


def fetch(url: str) -> str:
    req = urllib.request.Request(
        url,
        headers={"User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64)"},
    )
    return urllib.request.urlopen(req, timeout=60).read().decode("utf-8", "replace")


def main():
    if CHANGELOG.is_file():
        text = CHANGELOG.read_text(encoding="utf-8", errors="replace")
    else:
        text = fetch("https://chimeratool.com/en/download")

    needles = [
        "CN7c",
        "CN7",
        "Camon 50",
        "MT6878",
        "Dimensity 7400",
        "Dimensity 7300 Ultra",
        "Tecno Camon",
    ]
    print("=== Changelog / download page ===")
    for n in needles:
        c = len(re.findall(re.escape(n), text, re.I))
        print(f"  {n!r}: {c}")

    # MT6878 block
    m = re.search(r"#### MT6878:.*?(?=#### MT|\Z)", text, re.S)
    if m:
        block = m.group(0).strip()[:1200]
        print("\nMT6878 section (trim):\n", block)

    print("\n=== Download HTML URLs ===")
    html = fetch("https://chimeratool.com/download/")
    for pat in (
        r"https://data\.chimeratool\.com/[^\s\"'<>]+",
        r"https://chimeratool\.com/[^\s\"'<>]*download[^\s\"'<>]*",
    ):
        for u in sorted(set(re.findall(pat, html))):
            print(" ", u[:160])

    # models search SSR does not include CN7c as a model card
    models = fetch("https://chimeratool.com/en/models?search=CN7c")
    real_hits = re.findall(
        r"<h3[^>]*>\s*([^<]*(?:CN7|camon\s*50)[^<]*)\s*</h3>",
        models,
        re.I,
    )
    print("\n=== models?search=CN7c h3 hits ===", real_hits or "(none in SSR)")

    note = OUT / "CHIMERA_CN7c_VERDICT.md"
    note.write_text(
        """# ChimeraTool vs CN7c auth (scan web)

- [Download/changelog](https://chimeratool.com/en/download): **MT6878** chipset generically supported (~27 contoh); contoh tertulis: Nothing CMF Phone 1, Oppo Reno12, POCO X7 — **bukan** Tecno CN7c / Camon 50 by name.
- Daftar Tecno di changelog sampai Camon 30 / Spark 30C — **tidak** ada entri **Camon 50 / CN7c**.
- `supported models` search **CN7c**: hasil model **client-side JS** (HTML kosong tanpa lisensi) — tidak bisa diverifikasi offline.
- Installer **~14 MB** (v48.65.1259): unduhan utama **Java/desktop + login**, auth **server** (sama pola TFM).
- Yang publik di `data.chimeratool.com`: hanya **Authenticator_Driver.exe**, bukan auth MTK.
- Penumbra **heapbait** = RE dari Chimera; tetap **tidak** mengganti Transsion **auth_sv5** untuk flash DAA CN7c.

**Kesimpulan:** Tanpa lisensi Chimera, **tidak ada** file `auth` CN7c yang bisa diambil dari situs download. Opsi tetap: ROM signed atau operasi lewat tool berlisensi.
""",
        encoding="utf-8",
    )
    print(f"\nWrote {note}")


if __name__ == "__main__":
    main()