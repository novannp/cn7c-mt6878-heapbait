# CN7c / MT6878 - Indeks Kanonis

> English: [INDEX.md](INDEX.md)

## Perangkat dan hasil

- **Tecno Camon 50 Pro 5G / 50 Ultra 5G (CN7c)**, SoC **MT6878 / Dimensity 7300/7400** (hw `0x1375`), bootloop -> `vendor_boot_b` stock dipulihkan.
- Image: `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`
- SHA-256: `E1B819631996687A9C1C5DDA230D8909FE99D61576FB350C33EB021EFCCBE8D2`
- Status: **sukses**, HP boot normal.

## Disclaimer

Repositori ini adalah **catatan pemulihan khusus perangkat** Tecno Camon 50 Pro
5G / 50 Ultra 5G (CN7c, MT6878). Ini **bukan tool flashing MediaTek universal**.

Perangkat lain, meskipun memakai MT6878 atau chip Dimensity yang mirip, bisa
punya firmware, DA, layout partisi, auth, dan perilaku heap yang berbeda. Kalau
kamu memakai bagian mana pun dari pekerjaan ini di perangkat lain, kamu harus
melakukan **riset dan pengujian sendiri**; jangan langsung flash atau memakai
ulang offset, pad, payload, atau setting runner tanpa verifikasi. Risiko
ditanggung sendiri.

## Dokumen publik

| File | Isi |
|------|-----|
| [../README.md](../README.md) | Titik masuk proyek (EN) |
| [../README_ID.md](../README_ID.md) | Titik masuk proyek (ID) |
| [HEAPBAIT_T5_CN7C_EN.md](HEAPBAIT_T5_CN7C_EN.md) | Ringkasan teknis + reproduksi sukses (EN) |
| [HEAPBAIT_T5_CN7C_ID.md](HEAPBAIT_T5_CN7C_ID.md) | Ringkasan teknis + reproduksi sukses (ID) |
| [NEXT_CN7c_2026-12-03.md](NEXT_CN7c_2026-12-03.md) | Handoff pasca-pemulihan (EN) |
| [NEXT_CN7c_2026-12-03_ID.md](NEXT_CN7c_2026-12-03_ID.md) | Handoff pasca-pemulihan (ID) |
| [../da/README-DA.md](../da/README-DA.md) | Katalog Download Agent (EN) |
| [../da/README-DA_ID.md](../da/README-DA_ID.md) | Katalog Download Agent (ID) |
| [../patches/REAPPLY.md](../patches/REAPPLY.md) | Re-apply patch Penumbra MT6878 (EN) |
| [../patches/REAPPLY_ID.md](../patches/REAPPLY_ID.md) | Re-apply patch Penumbra MT6878 (ID) |
| [../CREDITS.md](../CREDITS.md) | Proyek upstream, penulis, dan lisensi (EN) |
| [../CREDITS_ID.md](../CREDITS_ID.md) | Proyek upstream, penulis, dan lisensi (ID) |
| [../LICENSE](../LICENSE) | AGPL-3.0-or-later |

## Log riset (Indonesia)

Ini adalah log riset asli yang detail. Ringkasan bahasa Inggris di atas adalah
titik masuk cepat; file-file ini menyimpan sejarah investigasi lengkap.

| File | Isi |
|------|-----|
| [HEAPBAIT_T5_CN7C.md](HEAPBAIT_T5_CN7C.md) | Log riset T5 HeapBait lengkap |
| [RESTART_KEMBALI_2026-12-03.md](RESTART_KEMBALI_2026-12-03.md) | Mulai dari nol: DA, HIT, HeapBait klasik |
| [SESSION_HANDOFF.md](SESSION_HANDOFF.md) | Arsip panjang: HeapBait v3, dispatcher |
| [HANDOFF_MT6878.md](HANDOFF_MT6878.md) | Handoff, blocker, langkah RE berikutnya |
| [RE_CN7c_EXPLOIT.md](RE_CN7c_EXPLOIT.md) | Catatan RE exploit |
| [HEAP_READ_HOST_FILE_CN7c.md](HEAP_READ_HOST_FILE_CN7c.md) | RE `read_host_file` / overflow UART |
| [GHIDRA_FINDINGS.md](GHIDRA_FINDINGS.md) | Temuan Ghidra |
| [ANALYSIS_TECNO_DA_PATCHED.md](ANALYSIS_TECNO_DA_PATCHED.md) | Analisis patch DA |
| [PROGRESS_FIX_HEAPBAIT.md](PROGRESS_FIX_HEAPBAIT.md) | Progres fix Stage 1-3 |
| [ROADMAP_MT6878.md](ROADMAP_MT6878.md) | Roadmap attack surface |
| [PRELOADER_DAA.md](PRELOADER_DAA.md) | Preloader DAA / `0x7024` |
| [FENRIR_CN7c.md](FENRIR_CN7c.md) | Catatan Fenrir/preloader |
| [LAPORAN_FLASH_CN7c.md](LAPORAN_FLASH_CN7c.md) | Laporan flash |
| [VERDICT_DEVICE_2026-03-23.md](VERDICT_DEVICE_2026-03-23.md) | Verdict perangkat |
| [issue_penumbra.md](issue_penumbra.md) | Laporan issue upstream |

## Reproduksi pemulihan

Gunakan hanya `vendor_boot_b`:

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
$env:HEAPBAIT_WRITE_IDLE_SEC    = '45'
$env:HEAPBAIT_WRITE_TIMEOUT_SEC = '900'
$env:HEAPBAIT_WRITE_PAD_LEN     = '0xBFF'
.\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop -ForceFlash
```

Jangan flash `preloader`/`lk`. Jangan hapus `nvram`, `nvdata`, `nvcfg`,
`protect1`, `protect2`, atau `proinfo`.

## Alamat penting (DA2 ARM64 @ `0x40000000`)

- `get_cmd_dpc()` -> struct @ **`0x40090030`**
- **`dpc->cb`** @ **`0x40090038`**, arg @ `0x40090040`
- Target fake header `ptr` = **`0x40090028`**
- `reg_func1` = **`0x40002DA8`**
- Dispatch Type-5 = **`0x40013854`**
- `mxmlDelete` = **`0x400136F8`**
- `read_host_file` = **`0x40035C1C`**
- Handler `WRITE-PARTITION` = **`0x4000367C`**

## Arsip auth / firmware

Catatan lama soal auth dan sumber firmware disimpan **lokal** di:

`C:\CN7c\CN7c_old_docs_2026-12-03`

File-file itu tidak menjadi bagian repositori ini dan tidak punya history Git
di sini. Log riset teknis di atas sengaja tetap disimpan di `docs/`.
