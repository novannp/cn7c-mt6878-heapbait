# Progress Fix HeapBait MT6878 (Tecno CN7c)

> **Kanonik:** salinan aktif ada di `C:\CN7c\mt6878-cn7c\docs\`. Koreksi alamat: `dpc->cb` = `0x40090038` (bukan `0x40090030`). Lihat [INDEX.md](INDEX.md).

## Tujuan
Flash `vendor_boot_b` stock di Tecno Camon 50 Pro 5G / 50 Ultra 5G (MT6878/Dimensity 7300/7400) yang bootloop.
Blocker: DAA (Transsion auth) + exploit HeapBait yang crash di Stage 3.

## Status & Temuan

### Fix yang SUDAH diterapkan di `C:\CN7c\penumbra-new\core\src\exploit\heapbait.rs`:

1. **Fix `read_ack` timeout** di `core/src/da/xml/protocol.rs` (line ~398):
   - `process_download_data` sekarang `port.set_timeout(timeout)` (MAX_TIMEOUT=10s) SEBELUM `read_ack` setelah `ack(Some(size))`.
   - Hasil: shellcode 80 MB (`0x5003734`) berhasil ke-upload ("Hakujoudai landed"). Stage 1 FIXED.

2. **Fix branch + swap** di `heapbait.rs`:
   - `build_shellcode`: menaruh instruksi `B #+0x800000` (`0x14200000`) di offset `SLED_OFF` NOP sled (skip korupsi di entry+8).
   - Stage 3: swap fake header → `prev = addr (shellcode)`, `next = dpc+8 (callback)`.
   - Tujuan: unlink write 1 = redirect callback, write 2 = korupsi [shellcode+8] yang di-skip branch.
   - **TAPI belum menyelesaikan** — crash masih di overflow (lihat bawah).

### Root cause yang teridentifikasi (2 masalah terpisah):

1. **`read_ack` timeout** (MIN_TIMEOUT 1s) — SUDAH FIX.

2. **Overflow Stage 3 korup chunk yang salah** — crash terjadi pas DA proses data overflow (sebelum "GETBAITED"/unlink), bukan di redirect.
   - Log: `send 0x1410` → DA balas header `0x4 bytes` → timeout (DA crash, payload 4 byte nggak nyampe).
   - Hipotesis: layout heap DA 2026-07-14 beda — buffer AIO2 (`0x1400`) dan XML filename buffer (5000 A's dari Stage 2) TIDAK bersebelahan seperti asumsi exploit.
   - Fix butuh: pahami urutan alokasi `fp_read_host_file` DA ini, lalu adjust size/posisi overflow Stage 3 (atau ukuran heap shaping Stage 2 "5000 A's").

### Fakta teknis penting (dari disassembly):
- Callback DPC di `0x40090030` (field pertama struct DPC, diisi `str x9,[x8]` di `0x7afc`).
- `find_dpc` return `0x40090028` (= callback - 8) — BENAR.
- Unlink heap manager (doubly-linked) di `0xc2a4` & `0xca90`:
  ```
  ldp x12,x13,[x10]   ; x12=prev, x13=next
  str x12,[x13]       ; [next]=prev
  str x13,[x12,#8]    ; [prev+8]=next
  ```
- `0x40090028` dan `0x40090030` = UNDEFINED instruction (capstone). `0x44800000` = `sdot` (valid).
- Nilai pointer DA2 selalu `0x00000000_40xxxxxx` → 8-byte write selalu ada 4 byte nol = `udf #0`.

## File penting
- Source penumbra: `C:\CN7c\penumbra-new\` (repo `shomykohai/penumbra`, commit `ba90a8c`).
- DA: `C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin`.
- Image stock: `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img` (SHA256 e1b81963...).
- Build: `cd C:\CN7c\penumbra-new && cargo build -p antumbra --no-default-features`.
- Run: `./target/debug/antumbra.exe -b libusb download vendor_boot_b "C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img" -d "C:\CN7c\firmware\...\DA_BR.bin" -v`.

## Next step (untuk fix overflow)
1. Reverse `fp_read_host_file` di DA2 (cari fungsi yang baca file upload) untuk paham ukuran buffer & urutan alokasi.
2. Tentukan chunk mana yang di-overflow 0x10 byte itu.
3. Adjust Stage 2 (5000 A's) / Stage 3 (advertise 0x13FC, send 0x1410) biar korup header chunk yang benar.

## Catatan driver/device
- Preloader `2000` = libusb-win32 (zadig), BROM `0003` = WinUSB/VCOM.
- Handshake flaky: butuh fresh plug (cabut USB → lepas baterai 5 detik → pasang → power 20 detik → colok).