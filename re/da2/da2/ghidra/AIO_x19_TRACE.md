# Trace AIO → `x19` → `mxmlDelete` (SECURITY-SET-ALLINONE-SIGNATURE)

Stock DA2 Ghidra export. Handler **`0x40008654`** belum ter-decompile terpisah di repo; pola = handler lain dengan `source_file` + `read_host_file`.

## Variabel host (Arm64 prolog)

| Simbol | Reg / spill | Makna |
|--------|-------------|--------|
| **arg tree root** | **x19** (handler) / `lVar3` (decomp) | Pointer root tree XML hasil parse — argumen **`mxmlDelete`** |
| cmd IO | x20 / param_1 | Context host download (vtable USB) |
| XML blob | x21 / param_2 | String CMD dari host |

**T5 salah kaprah:** `x19` **bukan** node spray @ `0x40328070`. Itu pointer ke node **calloc parse** (`FUN_400138D0`, 0x58 byte), allocated **sebelum** `read_host_file`.

## Urutan (§4.3 + handler `0x40007674` / `0x40007D54`)

```
1. tree = FUN_40011D38(0, param_2, &schema)     // 0x40011D38 — parse CMD XML → root tree
2. arg  = FUN_40013CF0(tree, "source_file")     // 0x40013CF0 — node arg (type 2)
3. path = FUN_40013694(arg_node)                // string "ovf.bin" @ node+0x30
4. ret  = FUN_40035BF0(param_1, path, &buf, &len)  // overflow ke heap buf
5a. error (ret < 0):
      log "Read host file failed"
      FUN_40035fcc(buf)                         // free download buffer (sering sebelum delete tree)
      FUN_400136CC(tree)                        // x19 = tree — bukan fake type-5 di buf
5b. success:
      FUN_400388AC(...)                         // setter global / parser side path
      FUN_400136CC(other_tree)
```

Live firmware: `mxmlDelete` ≈ **`0x400136F8`** (+0x2C); `type-5 blr` ≈ **`0x40013854`**.

## `FUN_40013CF0` (GET_NODE)

Walk tree dari root: match tag path (`source_file`, dll.), return **pointer node arg** (bukan root).  
Return type: masih node mxml; `FUN_40013694` baca **type==2** text @ +0x30.

## Kenapa T5 @ `0x50` miss (repair/ref sama)

1. **Spray** menimpa **region download buf** (`0x40328020`…) saat `read_host_file` loop.
2. **`mxmlDelete(x19)`** jalan pada **tree parse** di chunk **lain** (unless overflow **korupsi** pointer/link tree — belum terbukti di UART).
3. Fake type-5 di buf+0x50 hanya fire jika:
   - child-walk/unlink mengikuti pointer ke buf, **atau**
   - root/subtree **fisiknya** tertimpa dan masih dipakai sebagai node, **atau**
   - `free(buf)` reshuffle membuat chunk tree = layout palsu (hipotesis repair F).

4. Probe `SET-HOST-INFO` saat AIO open → **InvalidAck** → error path; **bukan** `ERR!UNSUPPORTED` → reg tidak diverifikasi di host.

## Cek di Ghidra (handler live `0x40008654`)

1. Xref ke `LAB_40008654` dari `FUN_4000301C`.
2. Cari call `FUN_40011D38` → simpan reg = **tree**.
3. Cari `FUN_40035BF0` path negatif → urutan `free(buf)` vs `FUN_400136CC(tree)`.
4. Break / log **`x19`** saat `mxmlDelete` entry — bandingkan alamat dengan **`0x40328070`** (target T5 hdr 0x50).

## Device runs (2026-12-03)

| Mode | pkt @0x50 | Host | Fault |
|------|-----------|------|-------|
| repair | 0xC0B | MISS_ALIVE / InvalidAck | none |
| ref (16 node) | **0x700B** | sama | none |

Ref tidak memperbaiki reg; tidak crash `0x1400…` pada run ini.

## Ref file

- `clean_mxmlDelete_reg_func1.c` — teardown type-5
- `decomp_0x40013CF0.c` — get node by path
- `handler_0x40007D54.c` — pola source_file + read fail + `mxmlDelete(tree)`
- `handler_0x40008654_reconstructed.c` — AIO error/success path (§4.3)

## Hipotesis exploit pasca-T15 (T16+)

**Bukan lagi:** sweep `F_SIZE` / `ref` packet / timing XX — semua **MISS_ALIVE** @ `hdr_off=0x50`.

### H1 — Korupsi parse tree (prioritas)

`mxmlDelete` hanya mengikuti **pointer di node tree** (`+0x08`…`+0x28`, child walk dari `+0x20`).  
Spray type-5 **detached** di download buf **tidak masuk walk** kecuali overflow menulis ulang field tree (mis. `root->first_child → 0x40328070`).  
Overflow `read_host_file` menulis `uVar5` byte dari `buf` user — dengan wrap chunk kecil, payload host tetap besar → korupsi **chunk di atas buf**, bukan “root = buf+0x50”.

**Cek:** UART/Ghidra log alamat **argumen** `mxmlDelete` (harus ≠ `0x40328070`); bandingkan jarak heap tree vs `C0=0x40328010`.

### H2 — Heap shaping `source_file`

Parse CMD mengalokasikan tree **sebelum** `calloc` buf. Filename panjang di XML (`HEAPBAIT_T5_FNAME_LEN` / `HEAPBAIT_T5_SOURCE_FILE`) bisa menggeser urutan chunk sehingga overflow menyentuh node `0x58` tree — lihat `heapbait.rs` Stage2 (5000×`A`).

### H3 — Jalur `dpc->cb` (`0x40090038`)

`RE_CN7c_EXPLOIT.md`: tulis size chunk → panggil `reg_func1` tanpa type-5. Orthogonal ke T5; butuh metadata chunk tepat saat `free(buf)` (repair F / merge).

### Urutan `free` vs `mxmlDelete` (handler)

| Handler | read_host_file fail |
|---------|---------------------|
| AIO `0x40008654` (§4.3) | `free(buf)` → `mxmlDelete(tree)` |
| EFUSE `0x40007674` | `mxmlDelete(tree)` → `free(buf)` |
| CERT `0x40007D54` | `free(buf)` → `mxmlDelete(tree)` |

CN7c probe NO_XX: error path via **XML nyelip ke loop download**, bukan urutan XX klasik — UART `Read host file failed` tetap tanpa `reg_func1`.

### UART `protocol buffer overflow` vs `Read host file failed` (CN7c, 2026-12-03 pagi)

| Pola UART | Konteks empiris | Arti RE |
|-----------|-----------------|---------|
| `Download…` lalu **overflow** saja | T5 stream **0xC0B**, ack wrap `0xFFFFFFFD` → chunk ~0x18, checked read loop | DA menolak **paket > sisa buffer** (`decomp_0x40035BF0` + `_DAT_400965f4` clamp). Bukan reg hit. |
| overflow lalu / + **`Read host file failed`** | Probe nyelip / error path | Download loop sempat jalan; teardown lebih dekat mxmlDelete. |
| Hanya `Read host file failed` | Baseline malam awal, `-NoXx` | Yang kita inginkan untuk UART oracle sebelum sweep tree. |

**T5 (spray 0xC0B) vs v3 (pkt ~0x60 @ hdr 0x50):** v3 kirim payload kecil + **XX drain** — uji apakah overflow UART hilang dan free/dpc path jalan tanpa type-5 tree.

### Device (tutup ref)

| Waktu | mode | nodes | pkt | Host |
|-------|------|-------|-----|------|
| 05:16 / **05:18 resmi** | ref | 1 | 0xE8B | MISS_ALIVE |
| 05:14 | ref | 16 | 0x700B | MISS_ALIVE |
| 05:05 P0 | repair | 1 | 0xC0B | MISS_ALIVE |