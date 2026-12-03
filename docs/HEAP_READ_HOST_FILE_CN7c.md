# RE Jalur A — `read_host_file` & UART overflow (CN7c, firmware DA)

**Binary live:** `C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin`  
**SHA-256:** `e02f35779091b30a9b400a9819ef3dc1df9925093b957c6279223c76e7cff072`  
**DA2 diekstrak:** `re\work\firmware_160SP03\da2_0x1375.bin` (465 400 B = `0x719F8`)

**Decomp lama** (`re\da2\da2\ghidra\decomp_0x40035BF0.c`) = build **2026-07-14**. Offset live **+0x2C** pada banyak simbol heap/USB.

---

## 1. Peta offset (stock vs firmware live)

| Simbol | Stock 2026-07-14 | Firmware 2026-03-11 (live) |
|--------|------------------|----------------------------|
| `fp_read_host_file` | `0x40035BF0` | **`0x40035C1C`** |
| `calloc` (wrap alloc) | `0x40035EA8` → `0x4000C3C8` | **`0x40035ED4`** → **`0x4000C3F4`** |
| read loop clamp | `0x40035F88` `cmp w8,w20` | sama relatif (+0x2C) |
| AIO handler | `0x40008654` | **`0x40008680`** |
| `mxmlDelete` | `0x400136CC` | **`0x400136F8`** |
| type-5 `blr` | `0x40013828` | **`0x40013854`** |
| `reg_func1` | `0x40002DA8` | **sama** |

`reg_func1` / handler AIO policy **tidak bergeser**; UART fault/type-5 **geser +0x2C**.

---

## 2. Dua pesan UART = dua fungsi

| String (VA firmware) | Fungsi | Arti |
|----------------------|--------|------|
| **`protocol buffer overflow`** (`0x40065A24`) | **`FUN_40035424`** @ `0x40035424` | Pembacaan USB **bertingkat**: `cmp` byte terbaca vs kuota iterasi (`0x400354A8`); kalau host kirim **lebih** dari yang diminta iterasi ini → log ini, return `0xC0010005…`. |
| **`USB error or buffer is too small`** (`0x40065A5C`) | **`read_host_file`** loop @ `0x40035F0C` / err path | USB gagal / non-OK / clamp read di **loop file** (bukan string di atas). |
| **`Dest XML file name buffer overflow`** (`0x40065AF9`) | path escape/snprint @ `0x4003596C` | Nama `source_file` terlalu panjang untuk buffer **0x400** stack. |
| **`Read host file failed`** | caller AIO setelah `read_host_file < 0` | Teardown normal (`free` + `mxmlDelete` tree). |

**Kesimpulan penting:** UART **`protocol buffer overflow` bukan bukti overflow heap** — sering artinya **protokol host ↔ `FUN_40035424` tidak selaras** (ukuran per-read).

---

## 3. Alur `read_host_file` (firmware, ringkas)

1. Bangun XML download (`FUN_4000EBA0`, stack **0x400** byte).
2. Handshake `OK` / size (`FUN_4000F780` → `uVar5`).
3. `*param_4 = uVar5`; kalau belum ada buf: **`calloc(1, uVar5+4)`** @ `0x40035ED4` (wrap → alloc kecil).
4. Loop @ `0x40035F14`:
   - Baca ACK host (harus `OK`).
   - **`local_len = min(uVar5 - uVar10, w20)`** — `w20` dari **`DAT_400965F4`** (pkt_size global, diisi runtime).
   - Panggil USB read **tepat `local_len` byte** ke `buf + uVar10`.
   - Ulangi sampai `uVar10 == uVar5` atau error.

Overflow heap **masih mungkin** hanya jika loop **benar-benar menulis** ke buffer kecil; tapi **sebelum itu** host harus memenuhi kontrak chunk.

---

## 4. Hipotesis: yang kelewat di Penumbra (T5 / v3)

Jalur **download resmi** (`protocol.rs` → `process_download_data`):

- Parse **`arg/packet_length`** dari `CMD:DOWNLOAD-FILE`.
- Per iterasi: `ack(0)` → `read_ack` → **`send(chunk ≤ packet_length)`** → `read_ack`.

Jalur **HeapBait T5 / v3** (`heapbait_t5.rs` / `heapbait_v3.rs`):

- Setelah ack size wrap: **`proto.send(port, &pkt)` sekali** (seluruh blob 0x40–0xC0B).
- **`read_ack` sekali**.

DA **`read_host_file` mengharapkan banyak iterasi** dengan panjang ≤ `min(sisa, pkt_size)` per call ke `FUN_40035424`. Satu paket USB besar / satu ack di akhir **tidak cocok** dengan `FUN_40035424` → **`protocol buffer overflow`** konsisten di log (termasuk paket kecil jika ada data nyangkut di pipe atau probe menyusul).

Ini menjelaskan mengapa:

- v3 **0x40–0x60** tetap overflow di UART (bukan cuma “geometry T5 salah”).
- **`Read host file failed`** kadang muncul bila loop sempat jalan lalu gagal di teardown — bukan bukti `reg_func1`.

**Belum diuji di device:** stream dengan **loop identik `process_download_data`** (chunk + ack per iterasi) lalu abort (`XX` / ERR) untuk masuk error path.

---

## 5. `mxmlDelete` vs spray (tetap berlaku)

Lihat `re/da2/da2/ghidra/AIO_x19_TRACE.md`: tree parse (`x19`) **≠** buffer download. Type-5 di buf @ `0x50` **tidak otomatis** dipanggil. Exploit butuh **korupsi tree (H1)** atau **shaping filename (H2)** — setelah protokol USB benar.

---

## 6. Rekomendasi urutan (setelah dokumen ini)

| Prioritas | Apa | Di mana |
|-----------|-----|---------|
| **B1** | **Sudah di kode (2026-12-03):** `penumbra/core/src/exploit/heap_aio_chunk.rs` — T5 + v3 pakai ini default. `HEAPBAIT_AIO_LEGACY=1` = perilaku lama. | Uji di device |
| **B2** | Satu run device: UART target **`Read host file failed`**, bukan overflow dulu; jangan `-NoXx` saat DA hidup | `run_t5_tune.ps1 -Ladder 50 -FnameLen 0` |
| **B3** | Kalau teardown OK: baru evaluasi H1/H2 (fname shaping, bukan sweep hdr) | `AIO_x19_TRACE.md` |
| PC | Opsional: nilai runtime `DAT_400965f4` dari log DA / dump | MEM oracle |

**Jangan** ulang sweep ladder tanpa **B1**.

---

## 7. Artefak

- DA2 firmware: `re\work\firmware_160SP03\da2_0x1375.bin`
- Ekstrak ulang: `python penumbra\scripts\extract_da.py "<DA_BR.bin>" 0x1375`

Terakhir diisi: 2026-12-03 (Jalur A PC).