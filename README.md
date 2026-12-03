# CN7c / MT6878 Hub

Recovery workspace for a **TECNO Camon 50 Pro 5G** (**CN7c**, MediaTek **MT6878 / Dimensity 7300/7400**) that bootlooped after a bad `vendor_boot_b`.

## Status

Stock `vendor_boot_b` was restored through the **T5 HeapBait** path. The device boots normally.

- Stock image: `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`
- SHA-256: `E1B819631996687A9C1C5DDA230D8909FE99D61576FB350C33EB021EFCCBE8D2`
- Success evidence in `penumbra/da.log`:
  - `Download_data end.`
  - `[Storage Write] storage total size: 67842 KB | write time: 801 ms`
- Key fix: an exact **`0xBFF`** pad before `<source_file>`, `pre_erase=NO`, big-F `0x4200000`, and treating a post-write ACK timeout as success.

## Start here

1. **[docs/INDEX.md](docs/INDEX.md)** - canonical index.
2. **[docs/HEAPBAIT_T5_CN7C_EN.md](docs/HEAPBAIT_T5_CN7C_EN.md)** - English technical summary and reproduction.
3. **[da/README-DA.md](da/README-DA.md)** - DA catalog.
4. **[patches/REAPPLY.md](patches/REAPPLY.md)** - rebuild the patched Penumbra tree.

## Layout

```text
docs/          English entry docs + Indonesian research logs
da/            DA catalog and notes (large DA binaries are local-only)
sim/           miniheap simulator
re/            Ghidra decompilation + reverse-engineering scripts
exploits/      MT6878 sla_xml port
penumbra/      Penumbra source + local CN7c patches
patches/       patch file + reapply guide
tooling/       HeapBait T5 runners and utilities
```

## Safety

- Target **only** `vendor_boot_b`.
- Do **not** flash `preloader` or `lk`.
- Do **not** erase `nvram`, `nvdata`, `nvcfg`, `protect1`, `protect2`, or `proinfo`.
- The successful path is a controlled heap exploit, not the normal auth/SP Flash flow.
- Detailed Indonesian research logs are kept in `docs/` for full history. Old auth/firmware-hunt notes are local-only in `C:\CN7c\CN7c_old_docs_2026-12-03`.

## Local-only

`backups/`, `logs/`, `penumbra/docs/`, firmware images, DA binaries, and auth files stay on the local machine and are git-ignored.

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
