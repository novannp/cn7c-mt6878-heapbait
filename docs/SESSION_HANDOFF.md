# SESSION HANDOFF â€” CN7c Heap Exploit (bacai ini dulu sebelum lanjut)

## TUJUAN
Unlock DAA/SLA di TECNO CN7c (MT6878, hw_code 0x1375) supaya bisa flash.
Chip = V6 BROM, semua exploit BROM (kamakiri2/carbonara/hashimoto) sudah di-patch MediaTek.
mtkclient JUGA stuck di chip ini (issue #461 TECNO POVA 7 = same chip, mereka bilang pakai penumbra).

## STATE SAAT INI (paling penting)

### Yang SUDAH JALAN:
- GUI `target\release\mtk-explorer.exe` â€” full chain: detect COM13 â†’ handshake â†’ DA1 â†’ BOOT-TO DA2 â†’ reopen port â†’ HeapBait
- Log DA (`[DA]` prefix) aktif â€” crash dump lengkap tiap data fault (register + PC + FAR)
- Log file `mtk-explorer.log` (fresh tiap launch)
- S1 (shellcode upload via normal AIO download) â€” WORKS
- Wrap overflow (advertise 0xFFFFFFFD â†’ calloc(1,1) â†’ overflow) â€” WORKS
- GETBAITED abort â†’ free download buffer â€” **SELAMAT** (END datang)

### Binary search overflow (hasil empiris device):
| Ovf size | Bytes | Hasil |
|----------|-------|-------|
| 0x01 | 1 byte nol | âœ… aman |
| 0x20 | [8B pad][SENT][SENT][0x10] (R' values) | âœ… aman |
| 0x30 | R' + header write {0x40090028, shellcode_addr} @+0x20 | âœ… aman, shellcode BELUM |
| 0x58 | R' + zeros | âŒ crash 0x1400000014000000 |
| 0x68 | R' + zeros + header @+0x58 | âŒ crash 0x1400000014000000 |
| spray | R' + {0x40090028, shellcode}Ã—64 | âŒ crash 0x1400000014000000 |
| SENT spray | R' + header setiap 0x68 + SENT filler | âŒ crash BARU: PC 0x4001373c (mxml), x0=ASCII |

### Yang tersisa (THE BLOCKER):
- Overflow past +0x20 menghantam mxml parse node data â†’ mxmlDelete crash sebelum dpc fires
- Write mechanism BENAR (free entry `str x9,[x8+0x10]` = unpaired arbitrary write)
- Tapi tidak bisa selectively write ke header chunk tanpa merusak data di antaranya
- Perlu: heap shaping supaya chunk target bersebelahan LANGSUNG dengan buffer

## KONVENSI HEAP (terverifikasi dari disasm + crash dump)

### calloc/malloc:
- Download buffer: `calloc(1, advertised+4)` di FUN_4000c3c8 (file 0xc3c8 da2_tecno.bin)
- Wrap: advertised=0xFFFFFFFD â†’ +4 wraps to 1 â†’ calloc(1,1) â†’ malloc(1) â†’ uVar1=0x18
- malloc_core (FUN_4000c4e0): uVar1 = align8(max(size+0x10, 0x18))
- ALIGNED path: x24=0x10, data = node+0x18 â†’ R' = node+0x28
- UNALIGNED path: x24=0, data = node+0x10 â†’ R' = node+0x18
- malloc header: {ptr@node+0, size@node+8} (ditulis via `stp x8,x9,[ret-0x10]`)
- Data = node+0x10 (unaligned) atau node+0x18 (aligned)

### free entry (FUN_4000c7b4 = 0x4000c474):
```
cbz x0, ret           ; if NULL return
ldp x8, x9, [x0-0x10] ; x8 = header.ptr, x9 = header.size
str x9, [x8, #0x10]   ; â˜… ARBITRARY WRITE: writes size at ptr+0x10
mov x0, x8
b heap_free(x8)       ; FUN_4000c7cc
```
- free(data) baca {ptr, size} dari data-0x10/data-0x08
- Kalau korup header chunk dengan {ptr=0x40090028, size=shellcode_addr}:
  â†’ free() nulis shellcode_addr di 0x40090038 = dpc->cb âœ“
  â†’ INI MEKANISME YANG BENAR (unpaired write, no paired-write problem!)

### heap_free (FUN_4000c7cc):
- Walk freelist dari head (SENT=0x40090190, head var di 0x40090198)
- Insert sorted (ascending address)
- Merge1: prev + prev.size == C â†’ absorb
- Merge2: C + C.size == pred â†’ absorb, unlink writes *(R'->prev+8) = R'->next

### dpc (Deferred Procedure Call):
- dpc struct: DPC_ADDR = 0x40090028, cb di +0x10 = 0x40090038, arg di +0x18
- cmd_loop cek dpc->cb != 0 â†’ call cb(arg) SETELAH END-RESP, SEBELUM parse cmd berikutnya
- mtkclient heapb8: set dpc_addr = DPC_ADDR â†’ write at dpc_addr+0x10 = cb âœ“

## PARAMS (dari hb_params.py, auto-extract):
```
HEAP_BASE = 0x4009F180
HEAP_SIZE = 0x32000000
THEHEAP = 0x40090138
DPC_ADDR = 0x40090028
CMD_LOOP = 0x4000bc78
SENT (freelist sentinel) = 0x40090190
HEAD variable = 0x40090198
VFY_POL = 0x400381B4
DL_POL = 0x40038324
HASH_BIND = 0x4003833C
GET_HW_SBC = 0x40046A20
VFY_SLA = 0x40009B84
SECURE_CMDS = 0x40002DA8
```

## SHELLCODE (hakujoudai):
- Payload: `core/payloads/hakujoudai.bin` (16748B, v6 format)
- Rust: `build_hakujoudai_core()` patch params â†’ hk (~8KB code portion)
- Shellcode_addr = heap_base + 0x289000 + sled/2 (sled=0x8000 NOP)
- Sled + hk diupload via S1 (normal AIO download)
- hk registers EXP-PATCH-MEM + EXP-CALL-FUNC commands
- Setelah hidup: `exp_patch_mem()` â†’ patch VFY_POL/DL_POL/HASH_BIND/GET_HW_SBC â†’ unlock

## DA1 VERIFIKASI (buntu, sudah confirmed):
- Fungsi verifikasi: 0x2000c00-0x2000f2c (file 0xc00-0xf2c da1_tecno.bin, BASE=0x02000000)
- SHA-256 hash compare byte-by-byte vs baked hash @ 0x20c8f58 (file 0xc8f58)
- Patched DA2 = DITOLAK baked hash
- Catatan lengkap: `analysis/da1_verify_notes.md`

## PRELOADER (belum dieksplorasi):
- File: `C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\preloader_cn7c_h788.bin`
- GFH FILE_INFO v1 di offset 0, load_addr=0x100000, file_size=0xD4064
- Code blob mulai offset 0x100 (b #0x110 + prologue ARM64)
- VA = file_off - 0x100 + 0x100000
- String 'Signature1' @0xAD6DE (CDI_Seal context â€” secure boot chain)

## â­â­ SESI 2026-11-29 (malam) â€” SLA = LAZY REGISTRATION (temuan kunci, koreksi SESI 10)

### Kenapa flash selalu gagal (jawaban definitif dari disasm DA2):
- **DA2 mendaftarkan command flash HANYA SETELAH VFY_SLA sukses**:
  handler `SECURITY-SET-FLASH-POLICY` (0x4000895c): download sig â†’ `VFY_SLA`
  (0x40009b84) â†’ **kalau lolos â†’ 0x40008A30 `bl 0x40002DA8`** (= reg_func1 =
  `SECURE_CMDS`) yang mendaftarkan GET-HW-INFO, WRITE-PARTITION, READ-FLASH,
  ERASE-PARTITION, REBOOT, HOST-SUPPORTED-COMMANDS, SET-HOST-INFO, dll.
- Boot DA2 (0x40002634) hanya mendaftarkan: NOTIFY-INIT-HW, GET-SYS-PROPERTY,
  SECURITY-SET-ALLINONE-SIGNATURE, SECURITY-GET-DEV-FW-INFO,
  SECURITY-SET-FLASH-POLICY (+ set property DA.SLA="ENABLED" hardcoded).
- Makanya `GET-HW-INFO` â†’ "unknown_command_guard / Unsupported command" â€”
  command-nya BELUM ADA di table. **Kesimpulan SESI 10 ("SLA host-side saja")
  SALAH** â€” DA enforce SLA via lazy registration.
- VFY_SLA detail: cek flag `0x40090068` bit0 (fw info initialized â€” di-set via
  SECURITY-GET-DEV-FW-INFO) â†’ crypto verify 0x40040f6c (RSA-like, gak forgeable).
  Dummy sig kemarin gagal karena flag fw-info belum di-set.

### Mekanika dispatcher (cmd_loop 0x4000bc78) â€” hasil disasm:
- Command list = linked list, head global `0x4006c2c0`, node {next, ctx, name, flag, handler}
- Field `ctx` = string versi protokol: "1" (0x40065c2d) / "2" (0x4005d51a) â€”
  dicocokkan dengan `<version>` XML (parser 0x4000f780). "1.0"/"1.1" â†’ 1 âœ“
- **Gate command: `*(0x40096600)` != 0 â†’ handler TIDAK dipanggil** (= status
  storage init; 0 = OK, terbukti 0 karena GET-SYS-PROPERTY jalan)
- **dpc struct: next@0x40090030, cb@0x40090038, arg@0x40090040** (get_dpc
  return 0x40090030). **cmd_loop panggil `dpc->cb(arg)` SETIAP command yang
  END-CMD-nya sukses terkirim (termasuk result ERR), tanpa validasi** â†’ setelah
  itu clear_dpc (cb & arg di-nol-kan).
- Kalau dpc->next (0x40090030) == string @0x40055d90 (7 char, kemungkinan
  "CMD:xxx") â†’ cmd_loop exit (= mekanisme reboot DA1â†’DA2: "@Protocol: DPC CALL")

### â­ HEAPBAIT v3 â€” desain baru (IMPLEMENTED, belum dites device):
**dpc->cb = reg_func1 LANGSUNG â€” tanpa shellcode!**
1. Tidak perlu S1/sled/hakujoudai â€” malah sled NOP (0x14000000) di freed chunks
   adalah penyebab crash `FAR 0x1400000014000000` (freelist walk baca kata sled
   sebagai pointer)!
2. Target fixed address: `{ptr=DPC_ADDR(0x40090028), size=SECURE_CMDS(0x40002DA8)}`
   â†’ free entry `str x9,[x8+0x10]` nulis reg_func1 ke dpc->cb (0x40090038)
3. Abort GETBAITED â†’ teardown mxmlDelete â†’ free â†’ write â†’ END-RESP â†’ dpc fire â†’
   **semua flash cmd kebuka** â†’ WRITE-PARTITION langsung bisa
4. Probe sukses gampang: SET-HOST-INFO (hanya diregister reg_func1) â†’ OK = sukses
5. Offset header configurable: env `HEAPBOOM_HDR_OFF` (default 0x58) /
   `HEAPBOOM_LADDER=58,68,48,78` (multi-attempt per sesi) / `HEAPBOOM_SHAPE=1`
   (heap shaping 5000B). Filler = blok {pad,SENT,SENT,0x10} (aman di +0x20).
6. Implementasi: `core/src/exploit/heapbait.rs` (antumbra, built) +
   `mtk_explorer.py` GUI (tombol "HeapBait v3" + input ladder + checkbox shaping;
   sukses â†’ auto WRITE-PARTITION vendor_boot_b kalau card Flash terisi)
7. Layout heap dari crash dump lama: buffer node 0x40328010, R'â‰ˆ0x40328028,
   parse node pertama â‰ˆ0x40328090 â†’ **header-nya â‰ˆ R'+0x58** (makanya default 58)
   â€” TAPI itu terukur dengan sled terkontaminasi; tanpa S1 layout bisa beda.

### Alur GUI setelah v3 sukses:
HeapBait v3 â†’ SET-HOST-INFO OK â†’ write_partition(vendor_boot_b) di sesi yang
sama â†’ device hidup lagi. Kalau WRITE-PARTITION ditolak policy (img_auth), cek
tabel policy @0x4006f900 state unlocked (belum pernah dicek!).

## REFERENSI R0rt1z2 (sesi 2026-11-29, dari page 2 repo list)

### â­ fenrir (github.com/R0rt1z2/fenrir, archived) â€” EXPLOIT BARU YANG RELEVAN
- Logic flaw MTK boot chain: **bootloader unlocked (seccfg) â†’ Preloader SKIP verifikasi `bl2_ext`**
- bl2_ext jalan di EL3 dan bertugas verifikasi semua image setelahnya â†’ chain of trust runtuh
- Patch intinya: `sec_get_vfy_policy()` dipaksa return 0
- Device support termasuk **TECNO Pova 4/4 Pro/5 (LG7n/LG8n/LH7n)** â†’ codebase Transsion, kemungkinan
  CN7c (MT6878) juga kena. Vivo X80 Pro bahkan nggak verifikasi bl2_ext walau LOCKED.
- Cara cek device baru: dump `expdb`, cari `[PART] img_auth_required = 0` saat load bl2_ext
- Catatan: repo diarchive karena pembajakan komersial; kaeru ARM64 PoC miliknya TIDAK dipublikasi

### â­ sprig (github.com/R0rt1z2/sprig) â€” payload siap pakai untuk flaw fenrir
- Replacement `bl2_ext` (ARM64, EL3): patch preloader IN-MEMORY â†’ matikan SBC+SLA+DAA â†’ jump balik
  ke preloader handshake handler â†’ port preloader kedua (~8 dtk window) â†’ bisa pakai DA APAPUN
- Struktur: `payload/{main,patches,hooks,bldr}.c`, `entry.S`, `linker.ld`; `inject.py` injeksi ke lk.img
- Teknis: bl2_ext load @0x62F00000, VBAR_EL3 @0x62F02000, WAJIB cache maintenance sebelum jump balik
- Build: aarch64-none-elf-gcc (build.sh auto-download toolchain)

### Terapan ke CN7c (CATATAN: dead end untuk akses AWAL â€” butuh write lk via
### WRITE-PARTITION yang justru SLA-gated; baru berguna SETELAH v3 sukses):
1. Bootloader kita udah UNLOCKED â†’ cek apakah preloader MT6878 skip verifikasi bl2_ext (fenrir flaw)
2. Cek policy `lk` di state UNLOCKED dari tabel policy DA2 @0x4006f900 (SESI 10 cuma mencatat state
   secured = 0x02 img_auth_required; state unlocked belum dicek â€” kemungkinan 0 = raw write bebas)
3. Kalau lk writable: dump lk â†’ inject sprig ke bl2_ext â†’ flash patched lk â†’ reboot â†’ SBC/SLA/DAA mati
   â†’ DA apapun bisa dipakai (termasuk DA vulnerable 2024 utk HeapBait, atau langsung flash apapun)
4. Risiko: device "brick" sampai lk stock di-restore (sprig tidak lanjut boot normal) â†’ WAJIB backup lk dulu

### Repo lain page 2 (kurang relevan):
- kaeru = payload ARMv7 LK (MT6878 ARM64, no); SoC-BootROMs = cuma chip lama (s/d mt6895, no MT6878)
- mtkclient_2.1.2 fork = referensi; dump_pllk_log = butuh fastboot (tidak bisa); badcrc = unclear

### PRIORITAS (urut, update akhir sesi 2026-11-29 malam):
0. **Tes HeapBait v3 di GUI** (`python mtk_explorer.py`): colok device mode
   preloader (COM13) â†’ isi card Flash (image vendor_boot_b + partisi) â†’ klik
   "HeapBait v3". Default ladder 58. Kalau crash â†’ power-cycle â†’ ganti nilai
   kolom jadi offset lain (68, 48, 38, 78, 88 ...) / centang heap shaping.
   Sukses = log "SET-HOST-INFO OK â€” flash cmds REGISTERED" lalu auto-flash.
1. Kalau WRITE-PARTITION ditolak policy (img_auth_required): dump policy table
   @0x4006f900 (via READ setelah v3 sukses) â†’ cek kolom state unlocked
2. Kalau v3 mentok semua offset: heap layout perlu di-mapping ulang tanpa S1
   (crash dump baru dari setiap offset = data iterasi)
3. Setelah device hidup (atau setelah punya write access): jalur fenrir/sprig
   jadi opsi full-unlock permanen (lihat bagian REFERENSI)

## YANG SUDAH DICOBA DAN GAGAL:
1. âœ— Paired-write via merge2 unlink (desain lama): structurally flawed â€” write berpasangan selalu menulis prev-value di target eksekusi = UDF crash
2. âœ— Freelist hijack via R'->next = fake1: crash di walk berikutnya
3. âœ— Surgical overflow (normal size + oversized packet): DA DETECT â€” "protocol buffer overflow"
4. âœ— mtkclient heapb8: butuh unchecked read loop â€” DA kita CHECKED
5. âœ— mtkclient langsung: device muncul sebagai COM port, mtkclient pakai libusb â€” tidak compatible
6. âœ— Zeros/spray/SENT spray di overflow: crash di mxml parse (corrupt parse tree data)

## LANGKAH BERIKUTNYA (prioritas):
1. **Heap shaping** â€” bikin chunk target bersebelahan dengan download buffer:
   - Kirim AIO command dengan filename PANJANG (5000+ chars) sebelum download
   - Filename buffer = LIVE chunk yang di-free di teardown
   - Kalau filename buffer mendarat tepat setelah download buffer â†’ header write di +0x20 mengenai
2. **Analisa posisi chunk live vs download buffer** â€” dari crash dump:
   - Download buffer node = 0x40328010 (konsisten)
   - Parse nodes = 0x40328090+ (di ATAS buffer)
   - Perlu konfirmasi jarak exact dan stride
3. **Dua download** â€” download normal pertama buat "filler", download wrap kedua untuk overflow
4. Kalau semua gagal: pertimbangkan pendekatan non-heap

## FILES PENTING:
- `core/src/exploit/heapbait.rs` â€” exploit utama (lihat run_heapboom)
- `analysis/da2_tecno.bin` â€” binary DA2 untuk disasm
- `analysis/da1_tecno.bin` â€” binary DA1 untuk disasm
- `analysis/hb_params.py` â€” extracted params
- `analysis/da1_verify_notes.md` â€” catatan verifikasi DA1
- `heapboom_delta.txt` â€” override cmdbuf delta (0x10 saat ini)
- `heapboom_hdr.txt` â€” override header offset (tidak dipakai saat ini)
- `mtk-explorer.log` â€” log lengkap dengan DA crash dump

## WORKFLOW TEST DEVICE:
1. Cabut hape
2. Power-off TOTAL (tahan Power 15 detik)
3. Colok + tahan Vol
4. Klik HeapBait di GUI
5. Cek `mtk-explorer.log`

## TIPS:
- `taskkill /F /IM mtk-explorer.exe` sebelum rebuild (linker locked)
- Port device: COM13 (usbser, VID_0E8D/PID_2000)
- GUI pakai backend `serial` (bukan nusb/usb) â€” feature `serial` di gui/Cargo.toml
- DA log channel aktif: semua `[DA]` messages keliatan di log
- Crash dump dari DA lengkap: PC, FAR, ESR, semua register (x0-x29, sp, lr, elr)

## UPDATE SESI TERAKHIR

### Temuan penting dari blog R0rt1z2 (blog.r0rt1z2.com):
- heapb8 = heap overflow di DA2 USB file download handler
- Exploit chain: AIO#1 (shellcode) â†’ AIO#2 (filename 5000 chars untuk heap shaping) â†’ advertise 0x13FC â†’ send 0x1410 (overflow 0x10B persis ke header filename buffer) â†’ set {ptr=DPC-0x10, size=shellcode} â†’ abort â†’ mxmlDelete â†’ free() â†’ arbitrary write
- **FLOW PAIRED WRITE (str x9, [x8+0x10])** = free entry arbitrary write â€” MEKANISME YANG BENAR
- DA kita menolak surgical overflow: "protocol buffer overflow. USB error or buffer is too small" â€” read loop CEK packet vs remaining
- mtkclient heapb8 memerlukan unchecked read loop â€” DA kita CHECKED

### Hasil binary search overflow (final):
| Bytes | Isi | Hasil |
|-------|-----|-------|
| 0x01 | 1 byte nol | âœ… aman |
| 0x20 | R' values {SENT,SENT,0x10} | âœ… aman |
| 0x30 | R' + header {DPC_PTR, shellcode} @+0x20 | âœ… aman, shellcode belum |
| 0x58+ | dengan zeros/spray | âŒ crash mxml |
| dual write | 2 header writes + zeros | âŒ crash {-1,-1} chunk |
| SENT spray | header setiap 0x68 + SENT filler | âŒ crash mxml (walk ikut sentinel) |
| MERGE2 reverse | R'->prev=sled, R'->next=cb_slot | âŒ crash (belum terverifikasi detail) |

### Masalah yang tersisa:
1. **Wrap overflow = satu-satunya jalur** di DA kita (surgical overflow diblokir read check)
2. Wrap memberi buffer 1 byte â†’ overflow besar â†’ corrupt mxml parse nodes â†’ mxmlDelete crash
3. Tidak bisa selectively write ke chunk header tanpa merusak mxml data
4. Shellcode_addr cmdbuf-based (0x400A5190) sudah benar â€” masalahnya mxml corruption sebelum dpc fires

### Approach yang BELUM dicoba (untuk sesi berikutnya):
1. **Normal-size download + filename heap shaping** (mtkclient approach tepat):
   - Advertise size yang MATCH dengan freed chunk dari S2a shaping
   - Filename buffer mendarat SETELAH download buffer
   - Gunakan wrap hanya untuk BYPASS read check, tapi kirim data yang STOP tepat di header filename buffer
   - Perlu analisis posisi filename buffer vs download buffer di heap
2. **Analisis fp_read_host_file** untuk memahami di mana filename buffer dialokasikan relatif ke download buffer
3. **Cek apakah ada cara bypass read check** (misal: packet fragmentation, timing)
4. **kaeru repo** (R0rt1z2) = payload ARMv7 untuk LK â€” berguna SETELAH dapat code execution, bukan exploit

## SESI 2026-11-29 (malam banget) â€” HeapBait v3 lengkap + status preloader

### Status HeapBait v3 (DA2 heap exploit):
- **SLA = LAZY REGISTRATION** (terbukti): reg_func1 (0x40002DA8) hanya dipanggil
  setelah VFY_SLA sukses di handler SECURITY-SET-FLASH-POLICY (0x40008A30)
- **dpc->cb bisa diset** via free-entry write {ptr=DPC, size=REGFUNC1}
- **Overflow jalan** (data lewat buffer 1 byte, DA ack)
- **BLOKER: read loop DA menunggu 4GB** (wrap 0xFFFFFFFD):
  - GETBAITED = mati 15s (5/5 run, regardless of overflow size)
  - USB reset = DA reconnect tapi mati 15s setelah command pertama
  - Silence 45-66s = stuck (alive, tidak exit)
  - Semua command dikonsumsi sebagai data â†’ tidak pernah di-dispatch
- **VERDIK: registrasi TIDAK PERNAH terjadi** (semua "sukses" sebelumnya
  adalah transport-ack salah baca sebagai hasil command)

### Temuan preloader (baru dimulai):
- Base: 0x100000, code mulai file 0x100 (GFH FILE_INFO v1)
- Fungsi verifikasi signature: **0x18F7F0** (file 0x8F8F0)
  - 6 args, references "Signature1" @0x18F830
  - Calls hash/property functions di 0x18FEBC, 0x18FE84, 0x18FDB4
  - Error return: 0x1000A001 (STATUS_SECURITY_ERR)
- String "send_da" @ file 0xA785B (VA 0x1A775B)
- String "sig_len" @ file 0x9DEF3 (VA 0x19DDF3)
- String "Signature1" @ file 0xAD6DE (VA 0x1AD5DE)
- String "check header, err(signature" @ file 0xB35DA (VA 0x1B34DA)

### Langkah berikutnya preloader:
1. Trace fungsi 0x18F7F0 â€” cari di mana sig_len=0 menyebabkan crash
2. Cari caller dari 0x18F7F0 â†’ handler send_da di preloader
3. Analisis crash: OOB? null deref? division by zero?
4. Kalau exploitable â†’ buat payload â†’ patch DAA/SBC â†’ unlock

### Files penting sesi ini:
- `mtk_explorer.py` â€” GUI lengkap dengan HeapBait v3 + progress bar
- `mtk_xml.py` â€” XML DA protocol dengan progress callbacks
- `analysis/disas_*.py` â€” script disassembly preloader/DA2
- `analysis/da2_tecno.bin` â€” binary DA2 untuk disasm

## PRELOADER ANALYSIS â€” detail lengkap (sesi 2026-11-29 malam)

### Binary & layout:
- File: `preloader_cn7c_h788.bin` (852KB)
- GFH FILE_INFO v1 @ offset 0, load_addr = 0x100000 (GFH field @0x24)
- Code starts at file offset 0x100 (VA = file_off - 0x100 + 0x100000)
- ARM64, ~155K valid instructions

### Preloader command dispatcher (0x106B50):
- Main loop @ 0x106C90: reads 1 byte command
- Command table:
  - 0x95 â†’ get_hw_code (0x106E1C)
  - 0xA3 â†’ get_target_config (0x106D1C)
  - 0xD5 â†’ get_hw_cfg (0x106D68)
  - 0xD7 â†’ **send_da (0x106E6C)**
  - 0xD8 â†’ jump_da (0x106F70)
  - 0xE7 â†’ 0x106FA4
  - 0xFC â†’ 0x106FEC
  - 0xFD â†’ read32 (0x107004)
  - 0x80 â†’ write32 (0x107118)

### send_da handler (0x106E6C) â€” FLOW LENGKAP:
```
0x106E80: read address (via 0x1071D8)
0x106E90: read length â†’ w22
0x106EA4: read sig_len â†’ w25
0x106EB4: if length > 0x400000 â†’ error
0x106ED8: bl 0x1072F4 (unknown)
0x106EDC: memset(sp+0x58, 0, 0x14)
0x106EF0: save length/sig_len at sp+0x64
0x106EF4: bl 0x1750D4 (DA header parsing?)
0x106EF8-0x106F08: download DA to 0x40200000
0x106F0C-0x106F4C: XOR checksum loop
0x106F50: DAA check (bl 0x190AB8)
0x106F60: SLA check (bl 0x17CC50)
  â†’ if SLA active â†’ error 0x7024
0x10702C: if length > 0x100000 â†’ error 0x1D10
0x10703C: subs w1, length - sig_len
  â†’ if length <= sig_len â†’ error "da_len less than sig_len"
0x107054: bl 0x17CC3C (verify signature)
```

### Verify function (0x17CC3C):
```
cmp w3, #0x100     ; sig_len == 256?
b.ne â†’ return -1   ; BUKAN 256 â†’ return -1 (error, NO CRASH)
b 0x18B850         ; == 256 â†’ RSA-2048 verify
```
**sig_len=0 â†’ return -1 â†’ TIDAK crash di sini!**

### DAA check (0x190AB8):
```
ldr w2, [x8]       ; read target_config
cmp w2, #0x22      ; SBC+SLA+DAA
cmp w2, #0x11      ; SBC+DAA
```

### SLA check (0x17CC50):
```
adr x0, #0x1C1B00  ; some global
mov w1, #0x100     ; length
bl 0x18B7B4        ; compare/check
cbz w0 â†’ return 0  ; if 0 â†’ pass (go to verify)
â†’ else â†’ SLA error path
```

### Crash sig_len=0 â€” LOKASI BELUM KETEMU:
- Verify function return -1 (bukan crash)
- Fungsi 0x1750D4 (dipanggil sebelum download) â€” belum selesai dianalisis
- Crash mungkin terjadi di:
  a. Fungsi 0x1750D4 (DA header parsing dengan sig_len=0)
  b. USB read handler saat membaca parameter sig_len=0
  c. Path error setelah verify return -1
  d. Atau di antara checksum dan DAA check

### Langkah berikutnya preloader:
1. Disassemble 0x1750D4 â†’ 0x175100+ (DA header parsing)
2. Disassemble 0x1072F4 (dipanggil sebelum download)
3. Cari string "0x7024" / "7024" di sekitar error path
4. Test sig_len=0 lagi dengan logging lebih detail
5. Cek apakah crash di preloader mode atau BROM mode

### Update preloader (commit 5b6ff68):
- 0x1750D4 = DA header/EMI parser (baca 5 field Ã— 4 byte dari stack,
  cek magic 0x5A5B5A5B, store ke global struct @0x1E6000+0xD8)
- 0x1072F4 = bagian dari fungsi USB I/O (0x107264-0x1072C0)
- Sig_len=0 crash LOKASI MASIH BELUM KETEMU â€” verify function
  return -1 (bukan crash), header parser hanya store values
- Crash mungkin di: (a) USB read handler, (b) error response path,
  (c) sesuatu yang terjadi antara baca param dan mulai download
- Next: trace dengan logging detail di device, atau disassemble
  fungsi download 0x1072B0 untuk cek apakah sig_len=0 menyebabkan
  division by zero atau buffer underflow di checksum loop

## SESI RE-ANALISIS DA2 (dari nol) â€” T5 MODE ditambahkan

### Primitive baru: mxmlDelete type-5 = arbitrary call
- `mxmlDelete` @0x400136CC, node dtor @0x40013774 switch pada `node+0` (type 0-5)
- **type 5 â†’ `blr [node+0x38](node+0x30)`** = panggil fungsi apa pun, 1 arg
- Node mxml = chunk 0x68 (`calloc(1,0x58)`), stride tetap â†’ template bisa di-spray periodik
- Exit bersih: `+0x08=0` dan `+0x18=0` â†’ traversal berhenti â†’ root di-delete â†’ return normal
- Target ideal: `blr reg_func1(0x40002DA8)` â†’ flash cmds ter-register â†’ SET-HOST-INFO jalan
  â†’ TANPA shellcode, tanpa dpc timing, tetap butuh abort (USB reset) untuk memicu teardown

### dpc slot (dikoreksi):
- `0x40090028` = pointer ke download buffer besar (bukan dpc struct!)
- Struct dpc asli @ **0x40090030**: `{name@+0, cb@+8, arg@+0x10}` (accessor 0x40003428)
- Free-write `{ptr=0x40090028, size=X}` tetap valid: tulis X di 0x40090038 = cb
- Setelah cb fire: 0x40003434 clear slot; name=="reboot" â†’ exit loop (0x4000C160)

### Layout heap (empiris + disasm):
- buf data @0x40328020, chunk buf selesai +0x28 â†’ free region ~0x68 â†’
  node mxml live pertama â‰ˆ stream +0x70 (data +0x80) â€” INI hipotesis offset baru
- Ovff â‰¤0x30 sebelumnya "aman" karena masih di dalam gap â†’ targetnya salah,
  bukan tulisannya
- mxml node field: type@+0, links +0x08/+0x10/+0x18/+0x20/+0x28, +0x30/+0x38 utk type5

### Jalur alternatif:
- Helper download generik `0x40035bf0` punya wrap bug sama; dipakai AIO (0x40008654)
  DAN SECURITY-SET-FLASH-POLICY (0x4000895C) â†’ beda heap adjacency

### Implementasi:
- `mtk_explorer.py` on_da2_heapboom: field ladder sekarang terima prefix:
  - `t5` atau `t5:80,78,70,...` â†’ T5 spray (default ladder phase 0x80..0x40, step 0x8)
  - `MAP` â†’ oracle marker
  - hex biasa â†’ mode lama (fake hdr {DPC,REGFUNC1})
- T5 stream: RBASE filler di gap â†’ 8 fake node stride 0x68:
  `{hdr{0x40090180,0}} + {type=5, links=0, +0x30=0, +0x38=REGFUNC1, +0x48=1}`
- Urutan tes device: colok COM13 â†’ isi field `t5` â†’ klik HeapBait v3 â†’
  tiap crash â†’ power-cycle â†’ otomatis coba phase berikutnya. Sukses =
  "SET-HOST-INFO OK â€” flash cmds REGISTERED" â†’ auto-flash vendor_boot_b

### Catatan CVE:
- CVE-2026-20483 (Telephony privesc, Android-side) relevan MT6878 tapi TIDAK
  membantu jalur DA/BROM â€” murni info tambahan, bukan bagian exploit.

## UPDATE 2026-12-03 03:15 - T5 ref/link/root/C1/FIX DA

Ringkasan lengkap ada di `docs/HEAPBAIT_T5_CN7C.md` bagian 12.

- FIX DA 2026-07-14 (DA2 `0x71A08`) tetap menghasilkan free-wrapper fault `PC=0x4000C7C0`, `FAR=0x40065C3D`, `iss=0x61`; fault terakhir yang tercatat paling konsisten dengan run 03:06.
- Run callback-ret `reg=0x40002DA4` (03:15) berhenti di `drain 220B: CMD:E...` sebelum probe; log run-nya **tidak mencatat fault baru**.
- `link` (`C1.next=0x403280C8`) ditolak; `root_size=0x20000` -> `heap_grow`/assert; `c1_size=0x20000` tidak memperbaiki target free.
- `SET-HOST-INFO END(OK)` masih belum pernah tercapai. Jangan flash.

## UPDATE 2026-12-03 09:49 - FnameLen 32 bukan T5

- Run 09:46/09:48/09:49 memakai `source_file_len=32`; `da.log` 26972-26976 berhenti di `protocol buffer overflow` / `USB error or buffer is too small`, tanpa `Read host file failed`, tanpa fault, dan tanpa `cmd_set_host_info`.
- Artinya T5 belum dieksekusi; `probe InvalidAck` bukan jawaban SET-HOST-INFO dan tidak boleh dianggap `MISS_ALIVE`.
- Perbaikan: guard `MAX_SAFE_SOURCE_FILE_LEN=16` di `heapbait_t5.rs` (override `HEAPBAIT_T5_ALLOW_LONG_FNAME=1` untuk T16), `Verdict::ProtocolDirty`, penolakan `-FnameLen >16` di tune/sweep, serta status runner `AIO_OVERFLOW` / `PROTO_DIRTY`.
- Run 09:49 memakai `skip drain (NO_XX)` lalu probe langsung; probe dikirim saat DA masih di `read_host_file` -> bisa dibaca sebagai data file. Sweep sekarang default mengirim `XX`/abort; `-NoXx` hanya untuk DA mati dan memberi peringatan.
- Baseline berikutnya: `-FnameLen 0` (`ovf.bin`), tanpa `-NoXx`, target UART `Read host file failed: ovf.bin`, lalu probe. Detail di `docs/HEAPBAIT_T5_CN7C.md` bagian 13.
## UPDATE 2026-12-03 10:16 - AIO bersih, loop DA tetap keluar

- Run `10:16:56` (`ovf.bin`, repair, nodes=1, tanpa NoXx/Oracle): UART `Download host file:ovf.bin` -> `Read host file failed: ovf.bin.`; tidak ada `protocol buffer overflow` dan tidak ada data fault.
- Drain: `4B: ERR` + `220B: CMD:E...`; probe SET-HOST-INFO timeout. `da.log` tidak punya `cmd_set_host_info`; DA reset ke preloader (`I'm alive`).
- Sebab statis: `FUN_4000bc78` mengirim CMD:ERROR lalu `_DAT_40090120=3` (baris 197-199) dan keluar loop (baris 222). `reg_func1` pada error path tidak bisa dipakai karena tabel command dibuang saat reset.
- Implementasi eksperimen `-ChainLoop` / `HEAPBAIT_T5_CHAIN_LOOP=1`: root callback **`0x4000BCA4`** (live cmd_loop), child callback `reg_func1`; `mxmlDelete` menjalankan child lalu root, sehingga loop rekursif menahan handler tetap hidup. (Koreksi: `0x4000BC78` bukan cmd_loop live; lihat update setelah 10:48.)
- Unit test T5: **8 passed**; `cargo build -p antumbra` sukses. Belum diuji device.
- Next: power-cycle, `.\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop`. Target: `Read host file failed` diikuti START XML, lalu probe `END(OK)`. Jangan flash sebelum itu.

## UPDATE 2026-12-03 10:30 - chain-loop assert line 93

- Run `10:30:04` chain-loop (`nodes=2`, `pkt 0x168B`, repair): UART `Read host file failed: ovf.bin.` lalu `ASSERT FAILED ... handler.c:93: NULL != var`; tidak ada START XML, tidak ada probe, tidak ada `END(OK)`. Host berhenti di `drain 4B: ERR`.
- Koreksi setelah disasm live: assert line 93 **bukan** kegagalan malloc. Callback root run 10:30 adalah `0x4000BC78`; di build live 142SP10 alamat itu adalah **blok assert `handler.c:93`** di dalam `FUN_4000BBF4` (`w3=0x5d`), bukan command loop. `blr` ke sana langsung memicu assert.
- Command loop live ada di `0x4000BCA4` (`main` `0x40002698` memanggilnya). `0x4000BC78` adalah alamat stock 2026-07-14; live bergeser +0x2C.
- Layout lama menaruh terminator 0x40 di antara child dan F; perbaikan `term_len=0` (F di `child+0x68`, packet `0x128B`) tetap benar untuk adjacency, tetapi **bukan** penyebab assert 10:30.
- Ditambahkan oracle reachability `-Marker`: callback `0x4000A060` + gate string `0x4005499A`.
- Verifikasi: `cargo test -p penumbra-mtk heapbait_t5` -> **8 passed**; `cargo build -p antumbra` sukses; parser dua script OK.

## UPDATE 2026-12-03 (setelah 10:48) - marker reachability + koreksi cmd_loop live

- Run marker `10:48:08` (`nodes=1`, `reg=0x4000A060`, gate `0x4005499A`, `pkt 0xC0B`) UART: `Read host file failed: ovf.bin.` -> `Stack corruption detected` -> `Backtrace[0]: 0x4000a088` -> stack-protector assert -> preloader `I'm alive`.
- `0x4000A088` berada di dalam logger `FUN_4000A060`; ini **membuktikan fake type-5 callback tercapai**. Logger gagal di stack protector sebelum mencetak baris marker, jadi tidak adanya `CMD:WRITE-PARTITION` tercetak bukan bukti reachability gagal.
- Root alignment `hdr_off=0x50` / root `0x40328070` konsisten dengan reachability ini.
- Live DA2 142SP10 diekstrak dari `DA_BR.bin` offset `0xC8044`, length `0x719F8`; file kerja `re/da2/live/da2_live_142SP10.bin`.
- Alur aktual T5: `SECURITY-SET-ALLINONE-SIGNATURE` handler live `0x40008654` -> `read_host_file 0x40035C1C` error -> `free(buf)` `0x400087BC` -> `mxmlDelete 0x400136F8` `0x4000875C` -> child type-5 callback `reg_func1 0x40002DA8` -> root callback `cmd_loop 0x4000BCA4`.
- `reg_func1` mendaftarkan 22 command via `FUN_4000BB30`, termasuk `CMD:SET-HOST-INFO` -> `0x40003518` dan `CMD:WRITE-PARTITION` -> `0x4000367C`. Registrasi sukses belum terbukti sampai probe `END(OK)`.
- Kode `heapbait_t5.rs` sudah dikoreksi: `CMD_LOOP = 0x4000BCA4`; log chain menampilkan `root=0x4000BCA4`.
- Next: power-cycle lalu **satu** run `.\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop`. Assert line 93 lagi = masih ada jalur ke `0x4000BC78` (bukan heap). Jangan flash sebelum `SET-HOST-INFO END(OK)`.
