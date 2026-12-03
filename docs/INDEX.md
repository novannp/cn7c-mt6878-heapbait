# CN7c / MT6878 - Canonical Index

> Bahasa Indonesia: [INDEX_ID.md](INDEX_ID.md)

## Disclaimer

This repository is a **device-specific recovery record** for the Tecno Camon 50
Pro 5G / 50 Ultra 5G (CN7c, MT6878). It is **not a universal MediaTek flashing
tool**. Other devices must be researched and tested independently; do not reuse
the offsets, pads, payloads, or runner settings without verification. Use at
your own risk.

## Device and result

- **Tecno Camon 50 Pro 5G / 50 Ultra 5G (CN7c)**, SoC **MT6878 / Dimensity 7300/7400** (hw `0x1375`), bootloop -> stock `vendor_boot_b` restored.
- Image: `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`
- SHA-256: `E1B819631996687A9C1C5DDA230D8909FE99D61576FB350C33EB021EFCCBE8D2`
- Status: **success**, phone boots normally.

## Public documents

| File | Content |
|------|---------|
| [../README.md](../README.md) | Project entry point (EN) |
| [../README_ID.md](../README_ID.md) | Project entry point (ID) |
| [HEAPBAIT_T5_CN7C_EN.md](HEAPBAIT_T5_CN7C_EN.md) | Technical summary + successful reproduction (EN) |
| [HEAPBAIT_T5_CN7C_ID.md](HEAPBAIT_T5_CN7C_ID.md) | Technical summary + successful reproduction (ID) |
| [NEXT_CN7c_2026-12-03.md](NEXT_CN7c_2026-12-03.md) | Post-recovery handoff and status (EN) |
| [NEXT_CN7c_2026-12-03_ID.md](NEXT_CN7c_2026-12-03_ID.md) | Post-recovery handoff and status (ID) |
| [../da/README-DA.md](../da/README-DA.md) | Download Agent catalog (EN) |
| [../da/README-DA_ID.md](../da/README-DA_ID.md) | Download Agent catalog (ID) |
| [../patches/REAPPLY.md](../patches/REAPPLY.md) | Re-apply the Penumbra MT6878 patch (EN) |
| [../patches/REAPPLY_ID.md](../patches/REAPPLY_ID.md) | Re-apply the Penumbra MT6878 patch (ID) |
| [../CREDITS.md](../CREDITS.md) | Upstream projects, authors, and licenses (EN) |
| [../CREDITS_ID.md](../CREDITS_ID.md) | Upstream projects, authors, and licenses (ID) |
| [../LICENSE](../LICENSE) | AGPL-3.0-or-later |

## Research logs (Indonesian)

These are the detailed original research logs. The English summary above is the
quick entry point; these files preserve the full investigation history.

| File | Content |
|------|---------|
| [HEAPBAIT_T5_CN7C.md](HEAPBAIT_T5_CN7C.md) | Full T5 HeapBait research log |
| [RESTART_KEMBALI_2026-12-03.md](RESTART_KEMBALI_2026-12-03.md) | Restart from zero: DA, HIT, classic HeapBait |
| [SESSION_HANDOFF.md](SESSION_HANDOFF.md) | Long archive: HeapBait v3, dispatcher |
| [HANDOFF_MT6878.md](HANDOFF_MT6878.md) | Handoff, blockers, next RE steps |
| [RE_CN7c_EXPLOIT.md](RE_CN7c_EXPLOIT.md) | Exploit RE notes |
| [HEAP_READ_HOST_FILE_CN7c.md](HEAP_READ_HOST_FILE_CN7c.md) | `read_host_file` / UART overflow RE |
| [GHIDRA_FINDINGS.md](GHIDRA_FINDINGS.md) | Ghidra findings |
| [ANALYSIS_TECNO_DA_PATCHED.md](ANALYSIS_TECNO_DA_PATCHED.md) | DA patch analysis |
| [PROGRESS_FIX_HEAPBAIT.md](PROGRESS_FIX_HEAPBAIT.md) | Stage 1-3 fix progress |
| [ROADMAP_MT6878.md](ROADMAP_MT6878.md) | Attack-surface roadmap |
| [PRELOADER_DAA.md](PRELOADER_DAA.md) | Preloader DAA / `0x7024` |
| [FENRIR_CN7c.md](FENRIR_CN7c.md) | Fenrir/preloader notes |
| [LAPORAN_FLASH_CN7c.md](LAPORAN_FLASH_CN7c.md) | Flash report |
| [VERDICT_DEVICE_2026-03-23.md](VERDICT_DEVICE_2026-03-23.md) | Device verdict |
| [issue_penumbra.md](issue_penumbra.md) | Upstream issue report |

## Reproducing the recovery

Use only `vendor_boot_b`:

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
$env:HEAPBAIT_WRITE_IDLE_SEC    = '45'
$env:HEAPBAIT_WRITE_TIMEOUT_SEC = '900'
$env:HEAPBAIT_WRITE_PAD_LEN     = '0xBFF'
.\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop -ForceFlash
```

Do not flash `preloader`/`lk`. Do not erase `nvram`, `nvdata`, `nvcfg`,
`protect1`, `protect2`, or `proinfo`.

## Important addresses (DA2 ARM64 @ `0x40000000`)

- `get_cmd_dpc()` -> struct @ **`0x40090030`**
- **`dpc->cb`** @ **`0x40090038`**, arg @ `0x40090040`
- Fake header target `ptr` = **`0x40090028`**
- `reg_func1` = **`0x40002DA8`**
- Type-5 dispatch = **`0x40013854`**
- `mxmlDelete` = **`0x400136F8`**
- `read_host_file` = **`0x40035C1C`**
- `WRITE-PARTITION` handler = **`0x4000367C`**

## Auth / firmware hunt archive

The old auth-hunt and firmware-source notes are kept **locally** in:

`C:\CN7c\CN7c_old_docs_2026-12-03`

They are not part of this repository and have no Git history here. The
technical research logs above are intentionally kept in `docs/`.
