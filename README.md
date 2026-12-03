# CN7c / MT6878 Hub

> Bahasa Indonesia: [README_ID.md](README_ID.md)

Recovery workspace for a **Tecno Camon 50 Pro 5G / 50 Ultra 5G** (**CN7c**, MediaTek **MT6878 / Dimensity 7300/7400**) that bootlooped after a bad `vendor_boot_b`.

## Disclaimer

This is a **device-specific recovery record** for the Tecno Camon 50 Pro 5G /
50 Ultra 5G (CN7c, MT6878). It is **not a universal MediaTek flashing tool**.

Other devices, even with MT6878 or a similar Dimensity chip, can have different
firmware, DA, partition layout, auth, and heap behavior. If you use any part of
this work on another device, you must do your **own research and testing**; do
not blindly reuse the offsets, pads, payloads, or runner settings. Use at your
own risk.

## Status

Stock `vendor_boot_b` was restored through the **T5 HeapBait** path. The device boots normally.

- Stock image: `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`
- SHA-256: `E1B819631996687A9C1C5DDA230D8909FE99D61576FB350C33EB021EFCCBE8D2`
- Success evidence in `penumbra/da.log`:
  - `Download_data end.`
  - `[Storage Write] storage total size: 67842 KB | write time: 801 ms`
- Key fix: an exact **`0xBFF`** pad before `<source_file>`, `pre_erase=NO`, big-F `0x4200000`, and treating a post-write ACK timeout as success.

## Start here

1. **Index:** [English](docs/INDEX.md) | [Bahasa Indonesia](docs/INDEX_ID.md)
2. **Technical summary:** [English](docs/HEAPBAIT_T5_CN7C_EN.md) | [Bahasa Indonesia](docs/HEAPBAIT_T5_CN7C_ID.md)
3. **DA catalog:** [English](da/README-DA.md) | [Bahasa Indonesia](da/README-DA_ID.md)
4. **Re-apply:** [English](patches/REAPPLY.md) | [Bahasa Indonesia](patches/REAPPLY_ID.md)

## GUI

Windows-only Python/Tkinter wrapper for the T5 recovery path:

```powershell
python .\cn7c_gui.py
```

Or double-click `run_gui.bat`.

The GUI uses the verified DA in `da/stock/` by default, writes only
`vendor_boot_b`, requires the confirmation checkbox, and does not touch
`preloader`/`lk` or NV partitions. It still runs the same PowerShell runner as
the CLI path.

## Layout

```text
docs/          English entry docs + Indonesian research logs
da/            DA catalog; verified success DA is in da/stock/
sim/           miniheap simulator
re/            Ghidra decompilation + reverse-engineering scripts
exploits/      MT6878 sla_xml port
penumbra/      Penumbra source + local CN7c patches
patches/       patch file + reapply guide
tooling/       HeapBait T5 runners and utilities
cn7c_gui.py    Python/Tkinter GUI for the T5 recovery
```

## Safety

- Target **only** `vendor_boot_b`.
- Do **not** flash `preloader` or `lk`.
- Do **not** erase `nvram`, `nvdata`, `nvcfg`, `protect1`, `protect2`, or `proinfo`.
- The successful path is a controlled heap exploit, not the normal auth/SP Flash flow.
- Detailed Indonesian research logs are kept in `docs/` for full history. Old auth/firmware-hunt notes are local-only in `C:\CN7c\CN7c_old_docs_2026-12-03`.

## Local-only

`backups/`, `logs/`, `penumbra/docs/`, firmware images, unverified DA binaries, and auth files stay on the local machine and are git-ignored. The verified success DA is tracked in `da/stock/`.

## Credits

See **[CREDITS.md](CREDITS.md)**. Upstream Penumbra/Antumbra is by **Shomy**
(`shomykohai`, AGPL-3.0-or-later); additional MediaTek research and tooling
credits are listed there.

## License

This repository is distributed under the **GNU Affero General Public License
v3.0 or later (AGPL-3.0-or-later)**. See **[LICENSE](LICENSE)**.

The included `penumbra/` tree keeps its upstream license and headers in
**[penumbra/LICENSE](penumbra/LICENSE)**. Third-party components remain under
their respective licenses; see **[CREDITS.md](CREDITS.md)**.
