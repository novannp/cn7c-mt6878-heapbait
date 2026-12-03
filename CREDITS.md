# Credits

> Bahasa Indonesia: [CREDITS_ID.md](CREDITS_ID.md)

This repository builds on the work of the MediaTek reverse-engineering and
custom-firmware community. Credit belongs to the original authors below.

## Upstream projects

- **[Penumbra / Antumbra](https://github.com/shomykohai/penumbra)** - **Shomy**
  ([@shomykohai](https://github.com/shomykohai)).
  Upstream Rust tooling, DA protocol implementation, and payload framework.
  Penumbra is licensed **AGPL-3.0-or-later**; the `penumbra/` tree keeps its
  original license and headers.
- **[hacc](https://github.com/shomykohai/hacc)** - Shomy. DA authentication and
  patch helpers used by Penumbra.
- **[mtk-payloads](https://github.com/shomykohai/mtk-payloads)** - Shomy.
  MediaTek payload collection referenced by Penumbra.
- **[mtkclient](https://github.com/bkerler/mtkclient)** - **bkerler**
  ([@bkerler](https://github.com/bkerler)). MediaTek BROM/preloader/DA tooling
  and protocol references.
- **[exploit_me](https://github.com/bkerler/exploit_me)** - bkerler. ARM64 heap
  exploitation exercises used as a conceptual reference.
- **[HeapB8 technical writeup](https://blog.r0rt1z2.com/posts/exploiting-mediatek-datwo/)**
  - **R0rt1z2** ([@R0rt1z2](https://github.com/R0rt1z2)). Background on MediaTek
  DA2 heap exploitation.
- **[Fenrir](https://github.com/R0rt1z2/fenrir)**,
  **[moto-experiments](https://github.com/R0rt1z2/moto-experiments)**, and
  **[kaeru](https://github.com/R0rt1z2/kaeru)** - R0rt1z2. Preloader/BROM
  references credited by Penumbra.
- **ChimeraTool team** ([chimeratool.com](https://chimeratool.com/)) - heapb8
  was originally reverse-engineered from ChimeraTool, as credited by Penumbra.

## Research and reference tools

- **MTK Explorer** (`exploits/sla_xml/explorer/mtk_explorer.py`) - T5/SLA flow
  reference used for the CN7c port.
- **Ghidra** - NSA. Used for DA1/DA2 decompilation and address recovery.
- **MediaTek / Transsion** - device firmware and DA binaries used for
  interoperability and recovery.

## This work

- **CN7c / MT6878 port, T5 HeapBait integration, runner changes, and the
  successful `vendor_boot_b` recovery** - **novannp**.
- Analysis and documentation assistance - OpenCode / DeepSeek V4.1 Flash.

## License

This repository is distributed under the **GNU Affero General Public License
v3.0 or later (AGPL-3.0-or-later)**. See [`LICENSE`](LICENSE).

The included **Penumbra** tree retains its original **AGPL-3.0-or-later**
license and headers. See [`penumbra/LICENSE`](penumbra/LICENSE).

Third-party components remain under their respective licenses. Check the
upstream projects above before redistributing or using their code commercially.
