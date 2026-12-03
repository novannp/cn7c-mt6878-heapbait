# Analisis DA2 TECNO CN7c (MT6878) - Build 2026-07-14

## Status Patches

| CVE | Deskripsi | Status |
|-----|-----------|--------|
| CVE-2025-20656 | XML expansion overflow (mxml_escape) | PATCHED - boundary check 0xBFA |
| CVE-2025-20658 | USB download overflow (read loop) | PATCHED - csel min(remaining, pkt_size) |
| Carbonara | DA1 hash bypass | PATCHED |

## Vektor Masih Terbuka: Integer Wrap Overflow

### Lokasi
- `fp_read_host_file` @ `0x40035bf0`
- Calloc wrap @ `0x40035ea8`: `add w1, w23, #4`
- Read loop @ `0x40035ef0`-`0x40035f94`

### Mekanisme
1. Host reply `OK@4294967292` (= 0xFFFFFFFC) sebagai file size
2. `mov w23, w0` -> w23 = 0xFFFFFFFC  
3. `add w1, w23, #4` -> w1 = 0 (32-bit wrap!)
4. `calloc(1, 0)` -> `malloc(0)` -> buffer 0x8 bytes user data
5. Read loop iter 1: `min(0xFFFFFFFC, pkt_size)` = pkt_size -> OVERFLOW
6. Iter 2: host abort (kirim non-OK) -> DA exit loop
7. Error path: caller `free(buffer)` @ `0x400087bc`
8. `mxmlDelete(tree)` @ `0x40008760` (cleanup)

### Primitif Eksploitasi

**Option A - Free list unlink (malloc side):**
- Overflow corrupt free chunk prev/next di free list
- Next malloc -> `list_delete` @ `0x4000c650`/`0x4000c65c`
- `item->next->prev = item->prev` -> arbitrary write

**Option B - Allocated chunk header corruption (free side):**
- Overflow corrupt `alloc_struct_begin` (ptr, size) dari neighbor allocated chunk
- Saat neighbor di-free: `ldp x8,x9,[x0,#-0x10]; str x9,[x8,#0x10]`
- Write `size` ke `ptr+0x10` -> overwrite DPC cb

### Target
- DPC struct @ `0x40090148` area (cek runtime)
- DPC cb offset +8 dari key

### Exploit Chain
1. AIO #1: upload NOP sled + hakujoudai shellcode
2. AIO #2: size=0xFFFFFFFC -> calloc(1,0) -> overflow -> corrupt heap
3. Abort -> free + mxmlDelete -> trigger write primitive
4. DPC cb overwritten -> shellcode exec on next command loop
5. hakujoudai: fix heap, register commands, flash vendor_boot_b

## Alamat Kunci (DA2 TECNO)

| Fungsi | Alamat |
|--------|--------|
| fp_read_host_file | 0x40035bf0 |
| calloc | 0x4000c3c8 |
| malloc | 0x4000c4e0 |
| free() wrapper | 0x4000c474 -> 0x4000c7b4 |
| heap_insert_free_chunk | 0x4000c7cc |
| list_delete (in malloc) | 0x4000c640 |
| DPC area | 0x40090148 |
| theheap struct | 0x40090158 |
| escape_filename | 0x400357d4 |
| AIO handler | 0x40008658 |
| set_all_in_one_sig_buf | 0x400388ac |
| AIO global ptr | [0x40096520] |
| pkt_size global | [0x400965f4] |
| stack canary global | [0x40070a68] |
