# Hub CN7c / MT6878

Ruang kerja pemulihan untuk **Tecno Camon 50 Pro 5G / 50 Ultra 5G**
(**CN7c**, MediaTek **MT6878 / Dimensity 7300/7400**) yang bootloop setelah
`vendor_boot_b` rusak.

> English: [README.md](README.md)

## Disclaimer

Ini adalah **catatan pemulihan khusus perangkat** Tecno Camon 50 Pro 5G / 50
Ultra 5G (CN7c, MT6878). Ini **bukan tool flashing MediaTek universal**.

Perangkat lain, meskipun memakai MT6878 atau chip Dimensity yang mirip, bisa
punya firmware, DA, layout partisi, auth, dan perilaku heap yang berbeda. Kalau
kamu memakai bagian mana pun dari pekerjaan ini di perangkat lain, kamu harus
melakukan **riset dan pengujian sendiri**; jangan langsung flash atau memakai
ulang offset, pad, payload, atau setting runner tanpa verifikasi. Risiko
ditanggung sendiri.

## Status

`vendor_boot_b` stock sudah dipulihkan lewat jalur **T5 HeapBait**. HP sudah
boot normal.

- Image stock: `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`
- SHA-256: `E1B819631996687A9C1C5DDA230D8909FE99D61576FB350C33EB021EFCCBE8D2`
- Bukti sukses di `penumbra/da.log`:
  - `Download_data end.`
  - `[Storage Write] storage total size: 67842 KB | write time: 801 ms`
- Perbaikan kunci: pad **`0xBFF`** tepat sebelum `<source_file>`,
  `pre_erase=NO`, big-F `0x4200000`, dan timeout ACK setelah write dianggap
  sukses.

## Mulai dari sini

1. **[docs/INDEX_ID.md](docs/INDEX_ID.md)** - indeks utama (ID).
2. **[docs/HEAPBAIT_T5_CN7C.md](docs/HEAPBAIT_T5_CN7C.md)** - log riset lengkap (ID).
3. **[docs/HEAPBAIT_T5_CN7C_EN.md](docs/HEAPBAIT_T5_CN7C_EN.md)** - ringkasan teknis (EN).
4. **[da/README-DA_ID.md](da/README-DA_ID.md)** - katalog DA.
5. **[patches/REAPPLY_ID.md](patches/REAPPLY_ID.md)** - rebuild Penumbra.

## Struktur

```text
docs/          Dokumen masuk EN + log riset Indonesia
da/            Katalog DA dan catatan (binary DA besar lokal)
sim/           Simulator miniheap
re/            Decompilasi Ghidra + skrip reverse-engineering
exploits/      Port sla_xml MT6878
penumbra/      Source Penumbra + patch lokal CN7c
patches/       Patch file + panduan re-apply
tooling/       Runner HeapBait T5 dan utilitas
```

## Keamanan

- Target **hanya** `vendor_boot_b`.
- **Jangan** flash `preloader` atau `lk`.
- **Jangan** hapus `nvram`, `nvdata`, `nvcfg`, `protect1`, `protect2`, atau
  `proinfo`.
- Jalur yang berhasil adalah eksploit heap terkendali, bukan alur auth/SP Flash
  normal.
- Log riset lengkap berbahasa Indonesia ada di `docs/`. Catatan lama soal
  auth/firmware disimpan lokal di `C:\CN7c\CN7c_old_docs_2026-12-03`.

## Lokal saja

`backups/`, `logs/`, `penumbra/docs/`, image firmware, binary DA, dan file auth
tetap di mesin lokal dan di-ignore oleh Git.

## Kredit

Lihat **[CREDITS_ID.md](CREDITS_ID.md)**. Penumbra/Antumbra upstream dibuat oleh
**Shomy** (`shomykohai`, AGPL-3.0-or-later); kredit riset dan tooling MediaTek
lain ada di sana.

## Lisensi

Repositori ini didistribusikan di bawah **GNU Affero General Public License
v3.0 atau lebih baru (AGPL-3.0-or-later)**. Lihat **[LICENSE](LICENSE)**.

Tree `penumbra/` tetap memakai lisensi dan header upstream di
**[penumbra/LICENSE](penumbra/LICENSE)**. Komponen pihak ketiga tetap memakai
lisensinya masing-masing; lihat **[CREDITS_ID.md](CREDITS_ID.md)**.
