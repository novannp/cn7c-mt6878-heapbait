# Roadmap — Cari exploit baru buat MT6878 (Dimensity 7300/7400)

## Tujuan
Flash `vendor_boot_b` di Tecno Camon 50 Pro 5G / 50 Ultra 5G (MT6878, hw 0x1375) yang bootloop,
tanpa auth SLA berbayar.

## Kenapa exploit lama buntu
- HeapBait (DA2) → DA patched (`fp_read_host_file` di-cap, string fix ada).
- Carbonara (DA1) → DA1 patched.
- Kamakiri/Linecode (BROM) → BROM 64-bit, payload cuma 32-bit, alamat nggak ada.

## Blocker nyata
DA SLA: `Server is not authenticated. Locked.` (dari da.log). Butuh bypass
code-exec di DA2 buat patch security (kayak HeapBait).

## Attack surface DA2 (34 cmd)
- Semua download host → `fp_read_host_file` (patched).
- Kandidat celah baru:
  1. `mxmlLoadString` (XML parser) — bug parsing tag/value?
  2. `CMD:WRITE-PRIVATE-CERT` — path tulis ke area security.
  3. String handling `CMD:SET-HOST-INFO` / dll.

## Langkah
1. [ ] RE `mxmlLoadString` — cari overflow parsing (panjang tag/value).
2. [ ] RE `WRITE-PRIVATE-CERT` — cek apakah skip SLA.
3. [ ] Kalau nemu primitive → boot shellcode hakujoudai → patch SLA/SBC.
4. [ ] Test flash vendor_boot_b.

## File penting
- DA2: `C:/CN7c/firmware/SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1/download_agent/DA_BR.bin`
  - region2 offset 0xc9144, len 0x71b08, code 0x71a08, addr 0x40000000.
- Payload source: `C:/CN7c/mtk-payloads` (secpatcher=Kamakiri, hakujoudai=HeapBait).
- mtkclient config MT6878: `brom_config.py:2094` (alamat Kamakiri masih komentar).

## Status exploit MT6878
| Exploit | Stage | Status |
|---|---|---|
| Kamakiri/Linecode | BROM | ❌ 64-bit, payload 32-bit, alamat kosong |
| Carbonara | DA1 | ❌ patched |
| HeapBait | DA2 | ❌ patched |