# Kredit

Repositori ini dibangun dari kerja komunitas reverse-engineering dan
custom-firmware MediaTek. Kredit utama diberikan kepada penulis asli di bawah.

> English: [CREDITS.md](CREDITS.md)

## Proyek upstream

- **[Penumbra / Antumbra](https://github.com/shomykohai/penumbra)** - **Shomy**
  ([@shomykohai](https://github.com/shomykohai)).
  Tooling Rust, implementasi protokol DA, dan framework payload upstream.
  Penumbra memakai lisensi **AGPL-3.0-or-later**; tree `penumbra/` tetap
  memakai lisensi dan header aslinya.
- **[hacc](https://github.com/shomykohai/hacc)** - Shomy. Helper autentikasi
  dan patch DA yang dipakai Penumbra.
- **[mtk-payloads](https://github.com/shomykohai/mtk-payloads)** - Shomy.
  Koleksi payload MediaTek yang direferensikan Penumbra.
- **[mtkclient](https://github.com/bkerler/mtkclient)** - **bkerler**
  ([@bkerler](https://github.com/bkerler)). Tooling dan referensi protokol
  BROM/preloader/DA MediaTek.
- **[exploit_me](https://github.com/bkerler/exploit_me)** - bkerler. Latihan
  eksploitasi heap ARM64 sebagai referensi konsep.
- **[HeapB8 technical writeup](https://blog.r0rt1z2.com/posts/exploiting-mediatek-datwo/)** -
  **R0rt1z2** ([@R0rt1z2](https://github.com/R0rt1z2)). Latar belakang
  eksploitasi heap DA2 MediaTek.
- **[Fenrir](https://github.com/R0rt1z2/fenrir)**,
  **[moto-experiments](https://github.com/R0rt1z2/moto-experiments)**, dan
  **[kaeru](https://github.com/R0rt1z2/kaeru)** - R0rt1z2. Referensi
  preloader/BROM yang dikreditkan Penumbra.
- **Tim ChimeraTool** ([chimeratool.com](https://chimeratool.com/)) - heapb8
  awalnya di-reverse-engineer dari ChimeraTool, sesuai kredit Penumbra.

## Tool riset dan referensi

- **MTK Explorer** (`exploits/sla_xml/explorer/mtk_explorer.py`) - referensi
  alur T5/SLA yang dipakai untuk port CN7c.
- **Ghidra** - NSA. Dipakai untuk decompilasi DA1/DA2 dan pemulihan alamat.
- **MediaTek / Transsion** - firmware perangkat dan binary DA untuk
  interoperability dan pemulihan.

## Pekerjaan ini

- **Port CN7c / MT6878, integrasi T5 HeapBait, perubahan runner, dan
  pemulihan `vendor_boot_b` yang berhasil** - **novannp**.
- Bantuan analisis dan dokumentasi - OpenCode / DeepSeek V4.1 Flash.

## Lisensi

Repositori ini didistribusikan di bawah **GNU Affero General Public License
v3.0 atau lebih baru (AGPL-3.0-or-later)**. Lihat [`LICENSE`](LICENSE).

Tree **Penumbra** yang disertakan tetap memakai lisensi dan header aslinya,
yaitu **AGPL-3.0-or-later**. Lihat [`penumbra/LICENSE`](penumbra/LICENSE).

Komponen pihak ketiga tetap memakai lisensinya masing-masing. Periksa proyek
upstream di atas sebelum mendistribusikan ulang atau memakai kodenya secara
komersial.
