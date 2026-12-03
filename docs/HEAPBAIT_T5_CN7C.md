# Handoff â€” HeapBait T5 (CN7c MT6878, restore `vendor_boot_b`)

> English summary: [HEAPBAIT_T5_CN7C_EN.md](HEAPBAIT_T5_CN7C_EN.md).
> Ringkasan Indonesia: [HEAPBAIT_T5_CN7C_ID.md](HEAPBAIT_T5_CN7C_ID.md).
> Credits and upstream licenses: [../CREDITS_ID.md](../CREDITS_ID.md).

## Disclaimer

Ini adalah catatan pemulihan **khusus** Tecno Camon 50 Pro 5G / 50 Ultra 5G
(CN7c, MT6878). Ini **bukan tool flashing MediaTek universal**. Perangkat lain,
meskipun memakai MT6878 atau chip Dimensity yang mirip, bisa punya firmware, DA,
layout partisi, auth, dan perilaku heap yang berbeda. Untuk perangkat lain,
kamu harus melakukan **riset dan pengujian sendiri**; jangan memakai ulang
offset, pad, payload, atau setting runner tanpa verifikasi. Risiko ditanggung
sendiri.

## Koreksi klaim (2026-12-02)

Dokumen asli mencampur fakta RE/log dengan overclaim. Yang di bawah ini mengikat; Â§2â€“Â§7 yang bertentangan dianggap salah.

**Benar**
- HP: Tecno Camon 50 Pro 5G / 50 Ultra 5G, **CN7c**, MT6878 / Dimensity 7300/7400, hw `0x1375`, subcode `0x8A00`. Nama **Ultra** hanya alias TFM/region, bukan nama kotak Indo.
- Image stock `vendor_boot_STOCK_16.3.0.160SP03.img` SHA-256 `E1B81963â€¦E8D2` (file 64 MiB, di-hash ulang).
- Live DA2: base `0x40000000`, size **`0x719F8`** (`penumbra\da.log`). Blob Ghidra `da2_code.bin` = **`0x71A08`** (beda 16 byte).
- Handshake: `DAA=true SLA=false SBC=true`. `SLA=false` **bukan** berarti command flash sudah terbuka.
- DA2 boot (`reg_func2` = `0x4000301C` live) hanya daftar: `NOTIFY-INIT-HW`, `SECURITY-SET-ALLINONE-SIGNATURE` â†’ `0x40008654`, `GET-SYS-PROPERTY`, `SECURITY-GET-DEV-FW-INFO`, `SECURITY-SET-FLASH-POLICY` â†’ `0x4000895C`, plus property `DA.SLA=ENABLED`.
- `reg_func1` = `0x40002DA8` live: daftar WRITE/READ/ERASE/SET-HOST-INFO/GET-HW-INFO/â€¦ **SET-HOST-INFO tidak pra-auth di DA2.**
- `SET-FLASH-POLICY`: `read_host_file` â†’ `FUN_40009B84` (VFY_SLA). **`FUN_40009B84` tidak memanggil `reg_func1`.** Kalau VFY lolos: `0x40008A30 bl 0x40002DA8`.
- Wrap calloc nyata: `0x40035ED4 add w1,w23,#4` lalu `calloc(1,w1)`. Allocator custom (bukan glibc).
- Log T5: AIO `ovf.bin` â†’ `Host notice error` â†’ `Read host file failed` â†’ data abort. Error path binary: `free(buf)` `0x400087BC` lalu `mxmlDelete` `0x4000875C`.
- Type-5 dispatch di **`0x40013854`** (`ldr x0,[x19,#0x30]; ldr x8,[x19,#0x38]; blr x8`) ada di live DA2.
- Marker run `10:48:08`: fake type-5 `blr` **terbukti tercapai** (logger diproses sampai PC `0x4000A088`, lalu stack-protector). Status registrasi `reg_func1` via probe `SET-HOST-INFO` **belum selesai diputuskan**.

### Koreksi 2 — urutan probe & status run terakhir (2026-12-02)

- **Urutan benar:** Boot DA2 → Spray T5 (SECURITY-SET-ALLINONE + stream) → Drain (XX) → **Probe = SET-HOST-INFO itu sendiri** (oracle). Hit = SET-HOST-INFO → END(OK). Log "SET-HOST-INFO OK" muncul setelah Hit. Setelah itu `patched=true` → skip `handle_sla` → lanjut download `vendor_boot_b`.
- **Hit ≠ pasti tertulisnya vendor_boot_b.** reg_func1 daftar command flash, tapi stock DA2 masih gate lain (dl_forbidden, SLA policy, dll). Hit = command sudah dikenal DA = bukti praktis SET-HOST-INFO END(OK).
- **Probe tidak pernah Hit / MissAlive** (semua run sampai 2026-12-03 ~03:15): pola `drain 4B: ERR` → probe timeout / hang drain — lihat §11.6. Tidak pernah MissAlive.
- **Drain 4B: ERR** = notifikasi teardown read_host_file/abort, bukan bukti Hit. Setelah ERR, probe langsung; timeout → DA stack/transport rusak, bukan menunggu auth dari host.
- **Fix node detached** mengubah gejala (lolos mxmlDelete) tapi **bukan bukti reg_func1 sukses**. Bukti Hit tetap END(OK) — belum pernah.
- **Kemungkinan konsisten**: DA mati/reset pasca-teardown spray; ladder fokus **`0x50`** (bukan sweep offset).

### Koreksi 3 — forensik fault `PC=0x40013720 FAR=0x9` (2026-12-02; disasm **stock** — live firmware beda §11.1)

- Instruksi di offset `0x13720` = `F900011F` → `str xzr,[x8]`: store nol 8 byte ke alamat di x8. PC ada di `FUN_400136cc` sebelum panggilan `FUN_40013774` di `0x40013774`.
- ESR `0x96000061`: EC=0x25 (data abort), ISS=0x61 (bit6=1 → tulis; DFSC=0x21 → alignment). FAR=9 → store 8 byte di alamat 9 → **alignment fault** (9 bukan kelipatan 8).
- `9 = node+8` → pointer node = **1** (garbage) saat store dilakukan. Unlink branch (`parent != 0`) yang dieksekusi → clear `*(node+8)`.
- Crash ini **sudah dilampaui** guard + alignment `0x50` (§11.4); tetap berguna sebagai contoh unlink alignment fault di stock.

**Salah / berlebihan**
- â€œCamon 50 Pro/Ultraâ€ sebagai satu device.
- Daftar pra-auth Â§4.1 (SET-HOST-INFO, DOWNLOAD-FILE, GET-HW-INFO, `MEM://`, â€¦): itu campur DA1 / host-side, bukan tabel DA2.
- â€œSetelah `reg_func1`, flash tanpa cek SLAâ€: command baru terdaftar; `WRITE-PARTITION` tetap `FUN_400383B8` (`dl_forbidden`).
- â€œPaket T5 benarâ€: `pkt_layout` hanya tes builder Rust, bukan geometri heap HP.
- â€œHeap-overflow tulis HIDUPâ€: overflow/korupsi + crash terbukti; **write terkontrol / type-5 `blr` tidak.**
- Crash `PC=0x40013720 FAR=0x9`: insn = `str xzr,[x8]`. `x8=9` â‡’ node `mxmlDelete` â‰ˆ **1**, bukan node spray `0x40328xxx`.
- Crash `FAR=0x1400000014000000`: pola sled `0x14000000` lama, **bukan** `RBASE=0x40328030`.
- â€œpage 0 = DA image ROâ€: mapping `vaddr 0x0 size 0x40000000 flags 0x16`; DA di `vaddr 0x40000000 flags 0x5`.
- `C0=0x40328010` / `RBASE=0x40328030` sebagai konstanta live: dump lama / DA `0x71A08`; dokumen sendiri bilang belum pasti.
- `0x400388AC` = `mxmlLoadString`: salah. Itu setter global AIO (`[0x40096520]=buf`). Parser XML = `0x40011D38`.
- â€œ`GET-SYS-PROPERTY` unknown = gerbang DA2â€: unknown di log = **DA1** (sebelum `BOOT-TO`). Setelah `dagent_register_commands`, yang unknown adalah `HOST-SUPPORTED-COMMANDS`.
- Â§7 â€œsatu jalan realistis `sla_hakujoudai`â€: reference Python juga gagal live; bukan jalur terbukti.
- `GHIDRA_FINDINGS.md` â€œBypass DAA/SLA BERHASILâ€ via skip `handle_sla` di host: **salah** sebagai bypass device (GPT tetap kosong / DAA lock).

---


## 1. Tujuan & batas (TIDAK BOLEH dilanggar)

- Pulihkan HP bootloop **Tecno Camon 50 Pro 5G / 50 Ultra 5G**, **CN7c**, **MT6878**, hw `0x1375`, `0x8A00`. (**Ultra** hanya alias TFM/region.)
  Stok partisi `vendor_boot_b`. **Free, nggak ada hardware paid.**
- **Gratis, no paid auth** (blacklist user): Tecno ASC, CM2MT2, TFM, ISP shop, Needrom/Firmware-Drive,
  `tecno.auth`/`REALME_MT6878.auth` (ada tapi **bukan `cn7c_h788`**), `SECURITY-SET-FLASH-POLICY` RSA tak terkalahkan.
- **No fastboot** (blacklist user; user bilang impossible). **Download Only.**
- **JANGAN** format/erase `nvram`,`nvdata`,`nvcfg`,`protect1`,`protect2`,`proinfo`; **JANGAN** tulis `preloader`,`lk`.
- Hanya **flash `vendor_boot_b`** (`WRITE-PARTITION`) dengan `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`,
  SHA-256 `E1B819631996687A9C1C5DDA230D8909FE99D61576FB350C33EB021EFCCBE8D2`.
- **User menjalankan command sendiri**; **jangan auto-loop exploit** di background. **Sweep `hdr_off` diminta berhenti.**

## 2. Kondisi final (JUJUR, match expectations)

**Tidak ada solusi pasti di sini.** Tidak bisa klaim `reg_func1` terpanggil. 

**Sudah TERBUKTI (statik + log hidup + test offline):**
- Paket T5 **builder kita benar**. `cargo test pkt_layout` **ok**. (Koreksi Â§0: ini tes builder Rust, **bukan** geometri heap HP.) 
- `CMD:SECURITY-SET-ALLINONE-SIGNATURE` â†’ `read_host_file` **membaca paket kita**; `read_ack` OK; `read_host_file` **balik error**; `free(buf)` **dipanggil**; `mxmlDelete(x19)` **dipanggil**. **Overflow/korupsi + crash terbukti; write terkontrol / type-5 `blr` TIDAK.** (Koreksi Â§0.)
- **Bug lama diperbaiki:** size-slot chunk (`C+0x08`) diisi **pointer** â†’ `free()` `next=C+0x4032xxxx` â†’ data abort. (match crash historis `FAR 0x1400000014000010`.) Sekarang `0x68`.
- `reg_func1` = **`0x40002DA8`**; type-5 dispatch **`0x40013854`**; `mxmlDelete` **`0x400136F8`** â†’ `FUN_40013774`. Semua dipetakan presisi (Â§4).

**Belum tercapai:** **`SET-HOST-INFO` belum pernah mengembalikan `END(OK)`**, sehingga flash `vendor_boot_b` masih harus menunggu oracle ini. Marker `10:48` membuktikan type-5 reached, bukan `reg_func1`-registered.

**Blocker (2026-12-03):** teardown heap (`free(buf)` / `mxmlDelete` / `free(root)`) @ **`hdr_off=0x50`** — bukan sweep ladder. Oracle memori tidak ada (Â§6). Node detached (+0x08..+0x28 = 0) tetap di packet.

## 3. Status live

`Hit` / `MissAlive` **belum pernah**. Terakhir **03:42** `reg=0`/`old` → reset (`da` #8). Tabel: **§11.6**; UART: **§11.5**.

## 4. Hasil reverse-engineering (dari `re\da2\da2\da2_code.bin`, base `0x40000000`)

### 4.1 Auth gate (kenapa butuh `reg_func1`)
`FUN_4000301C`(`0x4000301C`): **hanya** `CMD:NOTIFY-INIT-HW`, `CMD:SECURITY-SET-ALLINONE-SIGNATURE`â†’`0x40008654`, `CMD:GET-SYS-PROPERTY`, `CMD:SECURITY-GET-DEV-FW-INFO`(`0x400087C8`), `CMD:SECURITY-SET-FLASH-POLICY`(`0x4000895C`), + property `DA.SLA=ENABLED`. **(Koreksi Â§0; daftar lama salah.)** `SLA=false` **bukan** flash terbuka.
- `CMD:SECURITY-SET-FLASH-POLICY`â†’`FUN_40009B84`â†’**VFY_SLA RSA Transsion**. **`FUN_40009B84` tidak memanggil `reg_func1`.** kalau lolos `0x40008A30 bl 0x40002DA8`. `SLA signature invalid`=`0xC002004A`. 
- flash cmd hanya terdaftar setelah `reg_func1`. `MEM://` **string absent DA2**. (`GET-SYS-PROPERTY` `unknown` di log = **DA1**; setelah `dagent_register_commands`, yang unknown = `HOST-SUPPORTED-COMMANDS`.) 

### 4.2 `reg_func1`
**`0x40002DA8`.** Memanggil helper daftar command live `FUN_4000BB30` (`0x4000bb30`) ~24x utk mendaftarkan command flash (WRITE-PARTITION, READ-PARTITION, FORMAT, SET-HOST-INFO, GET-HW-INFO, ...), lalu `return`. **Command baru terdaftar; `WRITE-PARTITION` tetap `FUN_400383B8` (`dl_forbidden`).** (Koreksi Â§0; bukan "flash tanpa cek SLA".) Tujuan exploit. 

### 4.3 `CMD:SECURITY-SET-ALLINONE-SIGNATURE` handler `0x40008654`
```
0x40008654 prolog; cbz x20/x19
x0=0;x1=x19; FUN_40011D38 (parse XML)            0x40011D38
FUN_40013CF0 -> x19 (node)                        0x40013CF0 (name@+0x30, child@+0x20; int* indexing +8=+0x20...)
FUN_40013694(x19)->x21 (name)                     0x40013694 (type2->+0x30; type0->child->+0x30)
read_host_file(x20,x21,&buf(sp+0x10),&len(sp+0xc),"ovf.bin")  0x40035C1C
if ret<0 (tbnz w0,#0x1f):
   log; ldr x0,[sp+0x10]; FREE 0x4000C4A0 -> 0x4000C7E0   ; free(buf)
   mxmlDelete(x19) 0x400136F8                              ; 
else 0x400388AC (setter global AIO [0x40096520]=buf; parser XML=0x40011D38, bukan mxmlLoadString) -> mxmlDelete(that)
```
Error path **free(buf) sebelum mxmlDelete(x19).**

### 4.4 `read_host_file` **`0x40035C1C`** live
- `uVar5=len(host)` (`FUN_4000F780`). `if(*param_3==0) *param_3=FUN_4000C3C8(1,uVar5+4)`. 
- **`(uint)(uVar5+4)` 32-bit wrap.** kita kirim `OK@4294967293` (`WRAP_SIZE=0xFFFFFFFD`)â†’ `0xFFFFFFFD+4=1` â†’ **`calloc(1,1)`** (chunk `0x18`, 8 byte). (Koreksi Â§0: `0x40035ED4 add w1,w23,#4` lalu `calloc(1,w1)`.) 
- protokol: `CMD:DOWNLOAD-FILE`â†’`OK`, sizeâ†’`OK`, `OK@3`, pktâ†’`OK`, per-chunk `OK`, `XX`â†’error. referensi python `_ack();_ack(0xFFFFFFFD);_read_ack();_ack(0);_read_ack();_send_packet;_read_ack();_send_packet(b'XX')`.
- `*param_4=uVar5`; baca `uVar5` byte ke `buf` (**overflow**); error â†’ `0xc0010001`. read rendah OK. 

### 4.5 Allocator (BUKAN glibc! lihat Â§8)
`FUN_4000C4E0` malloc / `FUN_4000C3C8` calloc / `FUN_4000C7B4` freeâ†’`FUN_4000C7CC`.
- **chunk header `0x10`, `user=C+0x10`.** total `= max(align8(req+0x10),0x18)`. `malloc(0)`/`calloc(1,1)`â†’`0x18`, usable 8.
- **allocated:** `C+0x00=self`, `C+0x08=size`, data `C+0x10`. **freed:** `C+0x00=prev`,`C+0x08=next`,`C+0x10=size`. sentinel `0x40090190`. 
- **free(p):** `C=*(p-0x10)`; `size=*(p-8)`; **`C[+0x10]=size`**; `FUN_4000C7CC(C)`. 
- real free: `lVar3=C[+0x10]`; insert **addr-ordered** freelist; **merge-prev** `prev+prev.size==C`; **merge-next** `C+C.size==next_free`. **tidak ada tcache, tidak ada safe-linking, tidak ada PREV_INUSE, tidak ada `__malloc_hook`/`__free_hook`.** 
- heap globals `0x40090138`(base),`0x40090140`(size),`0x40090148`(free total),`0x40090150`(min),`0x40090190`(sentinel),`_DAT_40090198`. 
- **C0=buf chunk.** `C1=C0+0x18`. buffer user `0x40328020`, `C0=0x40328010`, `C1=0x40328028`, `C1 size=C1+0x10=stream+0x18`. `RBASE=0x40328030`. (dump lama DA `0x71a08`; build ini `0x719F8`; **belum pasti di sini**.) `0x40328xxx` heap, `dram base 0x40000000`, `page0 RO`, DA di `vaddr 0x40000000 flags 0x5`. 

### 4.6 mxml (`mxmlDelete` `0x400136CC`, node `0x58`)
`mxml_node`: +0x00 type, +0x08 next,+0x10 prev,+0x18 parent,+0x20 child,+0x28 last_child,+0x30 value/name,+0x48 flag. 
`mxmlDelete(p)`: if0 ret; `x9=*(p+0x18)`; **if `x9==0` skip unlink**; else unlink writing `*(x9+0x20)`,`*(x9+0x28)`,`*(p+8)`,`*(p+0x10)`,`*(next+0x10)`,`*(prev+8)`, clear p+0x08/+0x10/+0x18; then child walk +0x20; **FUN_40013774(p)**. 
`FUN_40013774`: `w8=*p; cmp w8,#5; b.hi; jump`; **type5 `0x40013828`: `ldr x0,[x19+0x30];cbz;ldr x8,[x19+0x38];cbz;blr x8`**; then `free(node)`. `FUN_400138D0`(mxml new)=`calloc(1,0x58)`,+0x48=1,+0x30=name. 

### 4.7 Konstruksi paket T5 kita (`build_pkt`, `heapbait_t5.rs`, **tested** `pkt_layout`)
- `WRAP_SIZE=0xFFFFFFFD`. `REG=reg=0x40002DA8`. `RBASE=0x40328030`. `N_NODES=16`. 
- `node_base=hdr_off-0x10 (min8)`, `hdr_off>=0x30`. 
- filler = qword **heap-valid** `RBASE+i*8` sampai `node_base`. **semua nonzero kecuali di T.** 
- per node k di `0x40328020+node_base+k*0x68+hdr_off-0x10...`: **chunk-header sebelum node**: `C=0x40328010+hdr_off+k*0x68`,`[C]=C`,`[C+8]=0x68`. node di `C+0x10`. total `0x68`. 
- node(0x58), **detached** (2026-12-02, fix crash `PC=0x40013720 FAR=0x9`): +0x00=5; +0x08=+0x10=+0x18=+0x20=+0x28=**0** (next/prev/parent/first_child/last_child = 0); +0x30=**0x40090030** (gate writable, bukan 1); +0x38=**reg**; +0x48=**0** (jangan 1); sisanya 0. (parent=0 → unlink skip, child=0 → child-walk skip; lihat koreksi §11.) 
- terminator 8 qword `[RBASE+0x400,0,RBASE+0x400,0,0,RBASE+0x400,RBASE+0x400,RBASE+0x400]`. 
- abort `XX`. ladder default fokus **`0x50`** (`DEFAULT_LADDER`); resume `.hb_t5_tried`. Guard: default **repair F** (`pkt ~0xC0`); A/B **`HEAPBAIT_T5_GUARD=old`** (`pkt ~0xA8B`).

## 5. Kode yang diubah (kami)
- `...\penumbra\core\src\exploit\heapbait_t5.rs`: size-slot `0x68`; `hdr_off>=0x30`; ladder step-8; `HEAPBAIT_T5_LADDER`; `HEAPBAIT_REGFUNC1`; resume; test `pkt_layout`. 
- `...\penumbra\core\src\exploit\heapbait.rs` hook `HEAPBAIT_T5`. `...\penumbra\core\src\da\xml\protocol.rs` skip `handle_sla`/`boot_extensions` saat patched. 
- **`cn7c_heapfix_ram.rs`:** sebelum T5, `HEAPBAIT_CN7C_HEAPFIX_RAM=1` → boot XML extensions + `ExtWriteMem` `0x4000C884`=`0d000014` (skip merge-prev; `DA_BR_heapfix.bin` tetap DAA-fail). **Stock 160SP03:** `CMD:BOOT-TO` → Unsupported — heapfix RAM tidak jalan; Carbonara juga patched (`2nd DA address is invalid`). 
- **`heapbait_flash::flash_write_timeout`:** `HEAPBAIT_WRITE_TIMEOUT_SEC` (default runner **900**) untuk inline/`WRITE-PARTITION` 64 MiB (host `MAX_TIMEOUT` 10 s pernah false-timeout, run `13-39-07`). 
- runner `...\tooling\run_heapbait_t5.ps1`: env `HEAPBAIT_T5=1`,`HEAPBAIT_FORCE=1`,`HEAPBAIT_CN7C_HEAPFIX_RAM=1` (default), `HEAPBAIT_FLASH_*` inline flash; log per-run; **DA stock `DA_BR.bin`.** 
- `C:\CN7c\mt6878-cn7c\DA_patched.bin` (`antumbra patch-da`). 

## 6. Yang SUDAH dicoba & GAGAL (jangan ulang)
- **Sweep `hdr_off`** (dozensÃ— reference + kami). 
- size-slot=pointer. `hdr_off<0x30`. 
- `peek`/`peek32` (DA Extensions "not loaded"). `pl-read32`(preloader onlyâ†’Data mismatch). `pl-brom-probe`,`pl-config`. 
- `CMD:GET-SYS-PROPERTY`â†’unknown. `CMD:SECURITY-GET-DEV-FW-INFO` terdaftar (belum konfirmasi output). 
- **`MEM://` absent DA2.** `CMD:UPLOAD-FILE`(no MEM),`CMD:FILE-SYS-OPERATION`,`CMD:BOOT-TO`... 
- **`mrdump`** partisi `0x771e7f8000` butuh flash-read (setelah `reg_func1`). 
- **`patch-da`**: `Patched DA SLA dummy`,`Patched DA2 security policy`,`Patched SBC disabled`, **`Could not find RSC function to inject Ext-Loader!`** + preloader `DA hash validation`. tidak ada memread. 
- **gdbserver** absent; **can't patch DA2** (hash); **no hardware** UART/gdb/JTAG. 
- **reference `sla`** hakujoudai: `DPC_ADDR=0x40090028`,`SECURE_CMDS=0x40002DA8`,`sla_hakujoudai.bin`,`hb_params.py`; **`dpc->cb` historis nggak kena** (HeapBait v3 juga gagal). 

## 7. Cara sebenarnya mencapai `reg_func1` + syarat
**Jalur teknis = T5 §4.7.** `mxmlDelete` → type5 → `blr reg` @ **`hdr_off=0x50`**. Live: stream OK, teardown heap/reset sebelum probe bermakna — §11.4, §11.6. **`reg_func1` belum terkonfirmasi.**
**Satu data runtime konkret yang perlu:** `x19` di `0x400136E0..0x40013724`, `x8/x9/x10/x11`, `x19+0x00..0x58`, **`C0`**, nilai `*C0`/`C1`. Sumber yang sah: **gdbâ†’DA + UART + DA-hash-bypass**, atau `mrdump`, atau memori-read yang terkonfirmasi, atau **chainload `sla_hakujoudai`**. 
**Setelah `CMD:SET-HOST-INFO END(OK)`:** flash `WRITE-PARTITION vendor_boot_b` + verify SHA-256; **jangan sentuh yg dilarang.** 
**Realistis tanpa hardware:** satu jalan `sla` chainload `sla_hakujoudai`, tapi reference python gagal live + `dpc->cb` historis nggak kena; sisanya bloker. **Tidak ada sweep.**

## 8. Referensi (wajib dicatat)
- **`https://github.com/bkerler/exploit_me`** (bkerler; CTF ARM/AARCH64; relevan **L7 heap overflow**, **L8 type-confusion 2-shot probeâ†’shot**, **L13 UAF**, **L16 double-free**, **L27 heap metadata corruption**, **L32 invalid-free**; GDB `gdb-multiarch`,`b *addr`,`x/4xg`,`info registers`, **info-leak oracle**, `patch-da`,`patch-da`...). 
- **skill `heap-exploitation`** (loaded ini; ptmalloc2/glibc). **PENTING: target kita BUKAN glibc.** Pinjam konsep (unlink, merge, leak, safe target) **tapi** allocator kita Â§4.5: custom addr-ordered freelist, **tidak ada tcache/safe-linking/PREV_INUSE/`__malloc_hook`**; jangan pakai safe-linking `(addr>>12)^ptr`, tcache key, House of Force/Einherjar-as-glibc, `__malloc_hook`/`__free_hook`. Cocok: **heap overflowâ†’next-chunk metadata**, **type-confusion**, **freelist `prev/next` korup**, **need heap leak**. 
- `...\exploits\sla_xml\explorer\mtk_explorer.py` T5 (~1486-1526), sla/abort (~1631-1674), `sla_hakujoudai.bin`,`sla_dummy.bin`. **reference Python juga gagal live.** 
- `mtkclient` (bkerler). 
- `docs\RE_CN7c_EXPLOIT.md`, `docs\GHIDRA_FINDINGS.md`, `docs\HEAPBAIT_T5_CN7C.md`. 
- DA2 decomp `re\da2\da2\ghidra\decomp_*.c`. helper `python C:\Users\VanzBro\AppData\Local\Temp\opencode\arm_dis.py START END`. 

## 9. Command (user jalankan; nggak auto)
```powershell
cd C:\CN7c\mt6878-cn7c\tooling
Remove-Item Env:HEAPBAIT_T5,Env:HEAPBAIT_FORCE,Env:HEAPBAIT_T5_LADDER -ErrorAction SilentlyContinue
Remove-Item ..\penumbra\.hb_t5_tried -ErrorAction SilentlyContinue
# Jalur T5 yang terbukti: preloader (Vol-, PID 2000), stock DA signed, tanpa auth.
.\run_heapbait_t5.ps1 -Ladder 50 -MaxRuns 1
Get-Content ..\penumbra\da.log -Tail 15

# BROM (PID 0003) butuh auth_sv5.auth cn7c_h788. Tanpa auth CN7c, jangan pakai switch ini.
# .\run_heapbait_t5.ps1 -Ladder 50 -MaxRuns 1 -CrashPreloader -Auth C:\path\auth_sv5.auth
```
+ `patch-da`:
```powershell
C:\CN7c\mt6878-cn7c\penumbra\target\debug\antumbra.exe patch-da <DA_BR.bin> C:\CN7c\mt6878-cn7c\DA_patched.bin -v
```
+ `sla` reference + `hb_params.py`. **Rebuild `cargo build` di `...\penumbra`.**

## 10. Konstanta
DA2 live base `0x40000000`,len `0x719F8`; blob `da2_code.bin` `0x71A08` (beda 16B); DA1 `0xC7F88`@`0x2000000`. `reg_func1 0x40002DA8`;`FUN_4000301C 0x4000301C`;`SET-FLASH-POLICY 0x4000895C`â†’`FUN_40009B84`;`SLA-sig-invalid 0xC002004A`;`reg 0x4000BB04`.
handler `0x40008654`;`read_host_file 0x40035BF0`;`0x400388AC`(AIO setter, parser XML=`0x40011D38`);`FUN_40013CF0 0x40013CF0`;`FUN_40013694 0x40013694`;`FUN_40011D38 0x40011D38`.
free `0x4000C474â†’0x4000C7B4`,`FUN_4000C7CC 0x4000C7CC`,`free-p 0x40035FCC`;malloc `0x4000C4E0`,calloc `0x4000C3C8`. `mxmlDelete 0x400136CC`,`FUN_40013774 0x40013774`,type5 `0x40013828`,`mxml-new 0x400138D0`. 
crash historis `PC=0x40013720`,`0x4000C860`,`0x4000C888`; live teardown `0x4000C7c0`/`0x4000C7ec` `FAR~0x40065c3x`; sled `FAR~0x1400…`. 
chunk `0x10`,user+`0x10`,`0x18`,`0x68`. `C0=0x40328010`,buf`0x40328020`,`C1=0x40328028`,`RBASE 0x40328030`,`0x40090190`,`0x40090028`,`page0-ro`,`mrdump 0x771e7f8000`. 
image `vendor_boot_STOCK_16.3.0.160SP03.img` SHA `E1B819631996687A9C1C5DDA230D8909FE99D61576FB350C33EB021EFCCBE8D2`. `cn7c_h788`,key V5. 
flash `vendor_boot_b` hanya. simpan `nvram,nvdata,nvcfg,protect1,protect2,proinfo`; tidak `preloader,lk`. 

## 11. Koreksi 2026-12-03 — build mismatch + crash T5

### 11.1 DA live bukan DA yang di-decompile
- Runner `run_heapbait_t5.ps1` memakai **firmware DA** `...\download_agent\DA_BR.bin` = build **2026-03-11**, DA2 code **0x719F8**.
- `re\da2\da2\da2_code.bin` = `da\stock\DA_BR_CN7c_stock.bin` = build **2026-07-14**, DA2 code **0x71A08**, hash `d5da3153e8c68ecb...`.
- Firmware DA2 hash `855366bc260ddff3...`; bukan file yang sama. Banyak fungsi setelah handler security bergeser **+0x2C**:

| fungsi | stock 2026-07-14 | firmware 2026-03-11 |
|---|---:|---:|
| `mxmlDelete` | `0x400136CC` | `0x400136F8` |
| `FUN_40013774` / type5 | `0x40013774` | `0x400137A0` |
| type5 case | `0x40013828` | `0x40013854` |
| `read_host_file` | `0x40035BF0` | `0x40035C1C` |
| `free` | `0x4000C7B4` | `0x4000C7E0` |
| `free_insert` | `0x4000C7CC` | `0x4000C7F8` |
| `malloc` | `0x4000C4E0` | `0x4000C50C` |
| `calloc` | `0x4000C3C8` | `0x4000C3F4` |
| XML parser | `0x40011D38` | `0x40011D64` |

- `reg_func1 0x40002DA8`, `handler_aio 0x40008654`, `handler_policy 0x4000895C` **sama** di kedua build, jadi konstanta `REG_FUNC1` masih benar. Tapi alamat crash/offset lain harus dibaca dari firmware, bukan stock.
- `PC=0x40013720` di live **firmware** adalah `str x11,[x10,#8]` (unlink `prev->next`), bukan `str xzr,[x8]` seperti di stock. `FAR=0x9` berarti `x10=1`, bukan `x8=9`.

### 11.2 Fix packet T5
- type-5 dtor firmware `0x40013854` hanya membaca `+0x30` (arg/gate) dan `+0x38` (callback); **tidak membaca `+0x48`**.
- Nilai `1` di `+0x48` (dan gate `1` di `+0x30`) bisa terbaca sebagai `prev` kalau node meleset alignment → `str x11,[x10,#8]` ke alamat 9 → `FAR=9`.
- Perubahan `heapbait_t5.rs`: `+0x48=0`; gate `+0x30=0x40090030` (writable, bukan 1). `reg_func1` mengabaikan `x0`, jadi aman. Test `pkt_layout` sudah disesuaikan dan `cargo build` OK.
- Ini belum tentu menyelesaikan seluruh T5; kalau crash berikutnya `FAR=0x40090038` berarti node masih meleset dan menulis ke DPC, bukan alignment fault. Log `da.log` tetap sumber kebenaran.

### 11.3 Jalur device & evolusi crash (ringkas)

- **Preloader COM14** (tanpa auth): satu-satunya jalur yang rutin naik DA2 + T5. **BROM** tanpa `cn7c_h788`: `0x7017` / DAA `0x7024` / `0x7009` (lihat baris 01:02–01:06 di §11.6).
- **Evolusi fault** (UART, bukan sweep ladder): `PC=0x4000C888` sled di `free(buf)` → guard C1 → align root **`0x40328070` → `hdr_off=0x50`** (bukan `0x70`/`0x58`) → guard lama + reg asli: `heap_grow` assert → repair **fake F** (`pkt~0xC0`) → teardown `PC~0x4000C7c0` `FAR~0x40065c3x` atau reset/`I'm alive` (stub `0x40002DA4`).
- **A/B guard:** `HEAPBAIT_T5_GUARD=old` → `pkt~0xA8B`; default repair F → `pkt~0xC0B`. `drain_abort` stop di `CMD:END` (maks 4 paket).
- **Stub `ret` / `reg=0`:** reset atau probe timeout — **bukan** bukti `reg_func1` jalan; masalah di teardown heap.

### 11.4 Paket & guard (implementasi)

Guard C1 di awal stream: `C0=0x40328010`, `C1=0x40328028`; `C1.prev/next=SENT`, `C1.size=0x18` (old) atau `C1.next=F`, `C1.size=0x38` @ `0x50` + fake **F** @ `0x403280C8` (`F.size=0x10000`). Root pal-su @ **`hdr_off=0x50`** → node `0x40328070`, type 5, callback `0x40002DA8`.

### 11.5 Indeks `da.log` (8 sesi AIO)

| # | Setelah `Read host file failed` | Gejala |
|---|--------------------------------|--------|
| 1 | ~L300 | (cuplikan awal) |
| 2 | sync fault | `PC=0x4000c860` `FAR=0x1400…` |
| 3 | sync fault | `PC=0x4000c6b8` |
| 4 | assert | `heap_grow` + `NULL != cmd` |
| 5 | sync fault | `PC=0x4000c7ec` `FAR=0x40065c35` |
| 6 | sync fault | `PC=0x4000c7c0` `FAR=0x40065c3d` |
| 7 | reset | `I'm alive` (stub ret, ~01:49–01:56) |
| **8** | reset | `I'm alive` (**03:42**, `reg=0` isolasi) |

Run host **32×**; dari ~#7 banyak yang **tanpa** sync fault di UART (cukup reset). Jangan `data fault | -Last 1` tanpa timestamp + `reg`.

### 11.6 Tabel kronologis run host (2026-12-03)

File: `logs\run_heapbait_t5_2026-12-03_<hh-mm-ss>.txt`. **Hasil:** `probe TO` = timeout + I/O 31; `hang` = putus setelah drain (belum probe); `—` = gagal sebelum T5.

| Waktu | Ldr | mode/guard | reg | pkt | DA2 | Hasil host |
|------:|-----|------------|-----|-----|-----|------------|
| 00:28 | 30 | — | DA8 | 6E0B | 719F8 | probe TO |
| 00:34 | 40 | — | DA8 | 6F0B | 719F8 | probe TO |
| 00:36 | — | — | — | — | 719F8 | timeout awal |
| 00:38 | 50 | — | DA8 | 700B | 719F8 | probe TO |
| 00:39 | 48 | — | DA8 | 6F8B | 719F8 | probe TO |
| 00:45 | 40 | — | DA8 | 6F0B | 719F8 | probe TO (`da` #2–3 era) |
| 00:53 | 40 | — | DA8 | 6F0B | 719F8 | probe TO |
| 00:59 | 40 | — | DA8 | 6F0B | 719F8 | probe TO |
| 01:02 | — | BROM | — | — | — | `0x7017` |
| 01:03 | — | BROM | — | — | — | `0x7017` |
| 01:05 | — | BROM+tecno | — | — | — | DAA `0x7024` |
| 01:06 | — | BROM+realme | — | — | — | `0x7009` |
| 01:11 | 40 | — | DA8 | 6F0B | 719F8 | probe TO |
| 01:18 | 30 | guard | DA8 | 6E0B | 719F8 | probe TO |
| 01:24 | 70 | guard | DA8 | 720B | 719F8 | probe TO |
| 01:28 | 50 | guard | DA8 | 700B | 719F8 | hang |
| 01:35 | 50 | guard | DA8 | A8B | 719F8 | hang |
| 01:38 | 58 | guard | DA8 | B0B | 719F8 | hang+220B |
| 01:41 | 60 | guard | DA8 | B8B | 719F8 | hang+220B |
| 01:45 | 50 | repair | DA8 | C0B | 719F8 | hang+220B |
| 01:49 | 50 | repair | DA4 | C0B | 719F8 | hang+220B (`da` #7?) |
| 01:56 | 50 | old | DA4 | A8B | 719F8 | hang+220B |
| 02:06 | 50 | old | 0 | A8B | 719F8 | hang+220B |
| 02:13 | 50 | old+prefix48 | 0 | 30B | 719F8 | hang+220B |
| 02:20 | 50 | ref×16 | 0 | 700B | 719F8 | probe TO |
| 02:37 | 50 | link | DA8 | A8B | 719F8 | probe TO |
| 02:41 | 50 | old | DA8 | A8B | 719F8 | hang |
| 02:45 | 50 | old | DA8 | A8B | 719F8 | probe TO |
| 03:06 | 50 | old | DA8 | A8B | 71A08 | probe TO |
| 03:15 | 50 | old | DA4 | A8B | 71A08 | hang+220B; berhenti sebelum probe; **tidak ada fault baru** |
| **03:42** | 50 | **old** | **0** | A8B | 719F8 | hang+220B; **`da` #8** `I'm alive` tanpa fault |
| **03:56** | 50 | repair | **0** | C0B | 719F8 | **probe TO** (drain+probe fix, tidak hang) |
| **03:56** | 50 | repair | **DA8** | C0B | 719F8 | **probe TO** + host I/O 31; UART `Read host file failed` → `I'm alive` (no fault) |
| **03:58** | 50 | **old** | **DA8** | A8B | 719F8 | drain ERR+TO; probe TO; UART **`heap_grow`** + **`ASSERT NULL != cmd`** (handler.c:76) |

`DA8` = `0x40002DA8`, `DA4` = stub `0x40002DA4`, `0` = skip `blr` (isolasi §11.7). **Hit/MissAlive: tidak ada.**

**Kesimpulan:** `reg=DA8` + **repair** → reset bersih (no fault). **`old`** (tanpa fake F, `C1.size=0x38` efektif) → heap korup sampai **assert command table** — lebih parah daripada repair. Host `Invalid packet header` setelah probe = antumbra lanjut **SLA** (diperbaiki: T5 Err tidak memanggil `handle_sla`).

### 11.7 Langkah berikutnya

1. ~~Isolasi `HEAPBAIT_REGFUNC1=0` + `HEAPBAIT_T5_GUARD=old`~~ — **selesai 03:42** (reset, bukan MissAlive).
2. ~~**Rebuild** + drain/probe bounded~~ — **selesai ~03:56** (tidak hang; probe TO bila DA reset).
3. **Run A — repair F** (prioritas): ~~`reg=0`~~ **selesai**; ~~`reg=DA8`~~ **selesai 03:56** (sama: probe TO). Berikutnya tweak heap guard:

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
cargo build -p antumbra --manifest-path ..\penumbra\Cargo.toml
Remove-Item Env:HEAPBAIT_T5_GUARD -ErrorAction SilentlyContinue
Remove-Item ..\penumbra\.hb_t5_tried -ErrorAction SilentlyContinue
$env:HEAPBAIT_REGFUNC1 = '0'
.\run_heapbait_t5.ps1 -Ladder 50 -MaxRuns 1
# oracle: MissAlive / probe TO / Hit — catat di tabel §11.6
```

4. ~~**Run B — old:**~~ **selesai 03:58** — assert `NULL != cmd`; prefer **repair** untuk langkah berikutnya.

**Status:** stream OK @ `0x50`; blocker **teardown / heap layout** — mode `old` memicu assert; repair hanya reset.

### 11.8 Sweep prefix (`old`, ladder `0x50`, 2026-12-03 ~04:05–04:21)

Gunakan **hanya** `HEAPBAIT_T5_GUARD=old` untuk prefix; **jangan** `repair` + `HEAPBAIT_T5_PREFIX` (C1→F tanpa F di wire).

| prefix | UART fault | Host |
|--------|------------|------|
| 0x30–0x88 | tidak | DA_DEAD, drain 220B |
| **0x90** + **DA8** | assert / hang cepat | DA_ASSERT atau drain TO |
| **0x90** + **reg=0** | tidak | DA_DEAD (reset halus) |
| 0xA8 | assert | DA_ASSERT |
| repair + 0x90 + DA8 | **0x4000c6b8** / 0x1400… | DA_CRASH |

**Batas:** byte **0x88–0x90** = mulai menulis **callback `reg_func1`** di node → teardown `old` jadi assert bila `reg=DA8`.

### 11.9 Tweak berikutnya (kode + device)

- Env baru: **`HEAPBAIT_T5_REPAIR_F_SIZE`** (default `0x10000`, ukuran fake chunk F).
- Helper: `tooling\run_t5_tune.ps1` — satu run dengan `-RepairFSize` / `-Reg`.

Urutan run (power-cycle tiap kali, **repair penuh**, tanpa prefix):

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
cargo build -p antumbra --manifest-path ..\penumbra\Cargo.toml

# T1 — fake F lebih kecil
.\run_t5_tune.ps1 -RepairFSize 0x1000 -Reg 0x40002DA8

# T2 — fake F lebih besar (malloc ruang)
.\run_t5_tune.ps1 -RepairFSize 0x20000 -Reg 0x40002DA8

# T3 — stub `ret` di callback (DA tetap hidup?)
.\run_t5_tune.ps1 -Reg 0x40002DA4
```

**Hasil T1–T3 (04:25–27):** `REPAIR_F_SIZE` `0x1000` / `0x20000` dan `reg=DA4` → sama **DA_DEAD**, no fault. Ukuran F bukan knob utama.

**T4–T6 (04:31–34):** semua **DA_DEAD**; T4 **InvalidAck** di probe (tanpa XX) = port masih ada jawaban. Pause 1.5s/3s tidak mengubah hasil.

**T4 ulang (04:35, InvalidAck→MissAlive):** **`HEAPBAIT_T5_NO_XX=1`** + repair penuh → **`MISS_ALIVE`** — **pertama kali DA XML tidak mati total**, tapi `reg_func1` belum (`InvalidAck`, bukan `ERR!UNSUPPORTED`). **XX** menyelesaikan teardown tapi membunuh sesi; **tanpa XX** sesi hidup, registrasi belum kena.

**Jalur `NO_XX`:** env `HEAPBAIT_T5_NO_XX=1` atau `run_t5_tune.ps1 -NoXx`.

**T9 (04:42):** teardown 8s + skip drain + probe 10s → tetap **InvalidAck** / **MISS_ALIVE**. Tunggan host tidak memicu `reg_func1` tanpa **XX** di device.

**T10 (04:47):** `-Race` tanpa jeda → **Invalid packet header** (probe terlalu cepat). Default baru: **250ms** setelah XX.

**T11 (04:49–50):** `-Race` + `PostXxMs` **800** dan **1500** → kedua probe **Invalid packet header** (log `(race) — DA mid-teardown`), lalu **DA_DEAD**. Jeda setelah `XX` **tidak** mengembalikan framing XML; sama seperti jalur `XX`+drain (sesi mati, no fault UART). **Hipotesis race timing ditutup.**

**Jalur stabil DA hidup:** `-NoXx` (MISS_ALIVE / InvalidAck). **Jangan** lanjut sweep `-Race` / `PostXxMs` di CN7c.

> **Koreksi 2026-12-03 09:49 (§13):** `-NoXx` memang membuat sesi XML tampak hidup, tetapi probe bisa dibaca sebagai data `read_host_file` -> `protocol buffer overflow` / `InvalidAck`; `MISS_ALIVE` bukan bukti T5. Untuk run T5 saat DA hidup, gunakan XX/abort lalu probe. Bagian T4/T15 di bawah adalah catatan historis.

**RE (§4.3):** `free(buf)` + `mxmlDelete(x19)` jalan pada **`read_host_file` return &lt;0** — pemicu termasuk **bukan-OK** di loop chunk (`Host notice error`), bukan hanya `XX`. Run **NO_XX** lama bisa **skip** error path (handler masih nunggu chunk) → probe `SET-HOST-INFO` tembak duluan → **InvalidAck** tanpa `reg_func1`.

**T12 (04:53–55, device):**

| Run | Konfig | Hasil |
|-----|--------|--------|
| T12a | `-NoXx` + host ERR (default lama) | `CMD:ERROR` ~220B → **probe TO → DA_DEAD** (no fault) |
| T12b | `-NoXx -NoHostErr` | **MISS_ALIVE** / InvalidAck |
| T12c | host ERR + `reg=DA4` | sama **DA_DEAD** |

**Kesimpulan:** di CN7c, **teardown penuh** (`ERR`/`XX`/`CMD:ERROR`) **membunuh sesi XML** seperti race; **bukan** graceful abort explorer. **`HEAPBAIT_T5_HOST_ERR` default sekarang off** — `-NoXx` saja = T12b (MISS_ALIVE).

Blocker tetap **geometri packet**: tanpa teardown, `mxmlDelete` tidak kena fake type-5; dengan teardown, DA reset sebelum `reg_func1` terlihat di probe.

**T14 — defer ERR (probe dulu, teardown, probe 2):**

```powershell
cargo build -p antumbra --manifest-path "C:\CN7c\mt6878-cn7c\penumbra\Cargo.toml"
Remove-Item "C:\CN7c\mt6878-cn7c\penumbra\.hb_t5_tried" -ErrorAction SilentlyContinue
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_tune.ps1" -NoXx -DeferErr -ProbeMax
```

**T14 (04:58–59):** probe 1 **InvalidAck** → pre-ERR **236B** → `defer: error AIO sudah di wire` (tanpa ERR ganda) → drain kosong → probe 2 **DA_DEAD**.

**UART (sesi sama):** setelah AIO → `protocol buffer overflow` → **`Read host file failed: ovf.bin`** — teardown **`read_host_file` jalan di probe 1** (XML nyelip ke loop download), bukan di defer. **`reg_func1` tetap tidak terlihat** (no assert). Probe 2 tidak informatif; default **skip probe 2** (`HEAPBAIT_T5_PROBE2=1` opt-in).

**Stop:** `-HostErr`, `-DeferErr` — tidak menyelamatkan sesi di CN7c. Basis eksperimen: **`-NoXx` saja** + oracle UART + packet @ `0x50`.

**T15 — packet sweep (device, power-cycle tiap baris):**

```powershell
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_sweep_noxx.ps1"
# atau satu run:
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_tune.ps1" -NoXx -ProbeMax -Oracle -RepairFSize 0x1000
```

Host: `MISS_ALIVE` / `InvalidAck`; oracle ERASE **hanya** jika SET-HOST dapat `ERR!UNSUPPORTED` (bukan InvalidAck).  
**P0 baseline (05:05):** InvalidAck → oracle **header invalid** — normal; lihat **UART oracle** di `HASIL T5`.  
**Sweep:** `run_t5_sweep_noxx.ps1` pakai **hashtable** `& $Tune @params` (bukan array `@("-NoXx",...)` — binding salah). Hapus env `HEAPBAIT_T5_PREFIX` sebelum sweep.

**Run rusak P0 (05:07):** args salah → tanpa `-NoXx`, ladder penuh, `prefix=50` + repair terpotong → **DA_CRASH** `0x4000c860` / `0x1400…` — **buang**, ulang sweep setelah fix script.

Env: `HEAPBAIT_T5_POST_STREAM_MS`, `HEAPBAIT_T5_ROOT_SIZE`, `HEAPBAIT_T5_C1_SIZE`, `-Oracle` → `HEAPBAIT_T5_ORACLE=1`.

### 11.10 Sweep T15 (2026-12-03 ~05:09–10, repair @ 0x50, `-NoXx -ProbeMax -Oracle`)

| Run | Knob | `pkt` | Host | UART fault |
|-----|------|-------|------|------------|
| P0 baseline | `f_sz=0x10000` | 0xC0B | MISS_ALIVE / InvalidAck | none |
| P1 | `REPAIR_F_SIZE=0x1000` | 0xC0B | sama | none |
| P2 | `REPAIR_F_SIZE=0x20000` | 0xC0B | sama | none |
| P3 | `ROOT_SIZE=0x200` | 0xC0B | sama | none |
| P4 | `ROOT_SIZE=0x1000` | 0xC0B | sama | none |
| P5 | `C1_SIZE=0x38` | 0xC0B (`c1_eff` tetap 0x38 repair) | sama | none |

Semua: `skip drain (NO_XX)` → probe bentrok AIO → oracle ERASE di-skip. **Tidak ada perbedaan** antara knob F/ROOT/C1; ukuran wire tetap **0xC0B**, `reg_func1` tidak terlihat.

**Verdict T15:** knob **F_SIZE / ROOT / C1** bukan blocker CN7c @ `0x50`. Blocker: **alignment `mxmlDelete(x19)` ↔ fake type-5** (atau teardown tidak sampai `blr` callback). Lanjut: RE apakah **x19** parse tree ≠ `0x40328070`, coba **ref explorer** (`-Ref` / `HEAPBAIT_T5_MODE=ref`, bukan hanya `HEAPBAIT_T5_REF` tanpa rebuild lama)

**Run 05:13:** user set `HEAPBAIT_T5_REF=1` tetapi log tetap **`mode=repair`** — env tidak terbaca (sekarang `HEAPBAIT_T5_REF` = alias `MODE=ref`). Ulang:

```powershell
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_tune.ps1" -NoXx -ProbeMax -Ref -Ladder 50
```

**Ref device (05:14–15):** `nodes=16`, **`pkt 0x700B`** — MISS_ALIVE, no fault.

**Ref 1 node (05:16, `HEAPBAIT_T5_NODES=1`):** `nodes=1`, **`pkt 0xE8B`** (lebih besar dari repair `0xC0B`, karena layout linked+filler explorer; bukan “setengah” 0x700B). Hasil host **sama**: MISS_ALIVE / InvalidAck.

| mode | nodes | pkt @0x50 |
|------|-------|-----------|
| repair | 1 | 0xC0B |
| ref | 1 | 0xE8B |
| ref | 16 | 0x700B |

> Catatan: `pkt 0x…B` di log = panjang hex + suffix unit `B`; `0xC0B` berarti `0xC0` byte, bukan `0xC0B` byte.

RE lanjut: [`re/da2/da2/ghidra/AIO_x19_TRACE.md`](../re/da2/da2/ghidra/AIO_x19_TRACE.md) — `x19` = parse tree, bukan spray `0x40328070`.

```powershell
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_tune.ps1" -NoXx -ProbeMax -Ref -Nodes 1 -Ladder 50
```

**Run resmi 05:18:** sama 05:16 — `pkt 0xE8B`, MISS_ALIVE; garis **ref @0x50** ditutup.

### 11.11 Lanjut T16 — tree vs spray (bukan pkt lagi)

Blocker: **`mxmlDelete(x19)`** pakai **parse tree** (`FUN_40011D38`), bukan node di buf `0x40328070`. Spray/ref hanya mengisi download buffer; child-walk tidak melihat fake type-5 kecuali overflow **korupsi pointer tree**.

RE: [`handler_0x40008654_reconstructed.c`](../re/da2/da2/ghidra/handler_0x40008654_reconstructed.c), [`AIO_x19_TRACE.md`](../re/da2/da2/ghidra/AIO_x19_TRACE.md) §H1–H3.

**Eksperimen device (setelah `cargo build`):**

```powershell
# Baseline shaping: filename 0x1000 byte (ulang tiap knob + power-cycle)
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_tune.ps1" -NoXx -ProbeMax -Ladder 50 -FnameLen 4096
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_tune.ps1" -NoXx -ProbeMax -Ladder 50 -FnameLen 5000
```

UART: catat apakah masih `Read host file failed` / `protocol buffer overflow`; cari assert di sekitar `0x40013854` (type-5 `blr`). Tanpa alamat `x19` live, andalkan **fault baru** atau **SET-HOST OK** — bukan sweep F/ref lagi.

### 11.12 T16 device (05:22–34)

| Waktu | `FnameLen` | Host | UART AIO |
|-------|------------|------|----------|
| 05:22 | 4096/5000 | MISS_ALIVE | `AAAA…` + **`protocol buffer overflow`** (tanpa `Read host file failed`) |
| 05:32 | 7 (`ovf.bin`) | MISS_ALIVE | `ovf.bin` + **overflow** (regresi vs malam awal) |
| 05:34 | **128** | MISS_ALIVE, pkt 0xC0B | `Download …AAAA…` + **overflow** |

**Koreksi arti UART:** `protocol buffer overflow` di CN7c **bukan hanya** snprintf filename 4k+ — juga muncul pada **128** dan kadang **`ovf.bin`** (`SESSION_HANDOFF.md`: DA **memeriksa** ukuran paket vs sisa download; overshoot disengaja T5 bisa kena deteksi ini). Jadi T16b fname ≠ satu-satunya faktor.

4k+ fname: gagal snprintf OUTBOUND XML (`decomp_0x40035BF0.c` stack `0x400`). **128** masih overflow — lihat §11.14 (deteksi paket + probe).

```powershell
# 32+ sudah memicu overflow; untuk eksperimen T16 pakai -AllowLongFname.
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_fname_sweep.ps1" -Lengths 0,8,16
```

**UART bagus:** `Read host file failed:` setelah `Download host file:` — bukan hanya `protocol buffer overflow`.

### 11.12b Koleksi hasil (tanpa copy-paste)

Setiap `run_heapbait_t5.ps1` / `run_t5_tune.ps1` menulis:

- `logs\t5_latest.json` — run terakhir (status, `source_file_len`, pkt, **UART AIO**)
- `logs\t5_collect.tsv` — riwayat (append)
- Terminal: baris **`UART AIO:`** di blok HASIL T5

Cek cepat:

```powershell
& "C:\CN7c\mt6878-cn7c\tooling\show_t5_latest.ps1"
```

Di chat cukup tulis **“cek hasil T5”** — agent baca `t5_latest.json` / tail `t5_collect.tsv`.

### 11.13a Run terakhir (05:39–42, baseline / T16c B)

Tiga run berturut: `ovf.bin`, **MISS_ALIVE**, UART = **`Download host file:ovf.bin` + `protocol buffer overflow`** (tanpa `Read host file failed`). Jeda 800ms/1.5s **belum** mengembalikan pola lama.

**05:45 (power-off total):** masih **overflow** — **5× sama** → **stop T5 knob** di device.

### 11.15 v3 — baseline wrap (T5 ditutup di device)

```powershell
Get-Process antumbra -ErrorAction SilentlyContinue | Stop-Process -Force
cd C:\CN7c\mt6878-cn7c\tooling
& ".\run_v3_tune.ps1"   # default: hdr=0x30, tanpa shape
```

Chat: **`cek hasil v3`** → `logs\v3_latest.json` + tail `da.log`.

(T5 @0x50 / fname / ladder — **jangan** diulang.)

### 11.16 v3 verdict device (2026-12-03 pagi)

| Run | shape | hdr | Host | UART (tipikal) |
|-----|-------|-----|------|----------------|
| 05:47 | off | 0x50 | **MISS** 0x60B ACK | overflow |
| 05:55 | two_phase 240 | 0x30 | **UNKNOWN** shape OK → **error 31** ovf | — |
| 05:56 | off | 0x30 | **MISS** 0x40B ACK | overflow |
| 05:58 | **inline** 240 | 0x30 | **MISS** 0x40B ACK (sama no-shape) | overflow |

**Kesimpulan (tutup heap device):** wrap + `{dpc,reg}` + shape inline/two_phase **tidak** memicu `reg_func1` di DA stock CN7c. UART **`protocol buffer overflow`** konsisten — bukan cuma pkt T5 besar.

**B1 (2026-12-03):** stream AIO sekarang **per-chunk** (`heap_aio_chunk.rs`) — ulang device sebelum putus (lihat `HEAP_READ_HOST_FILE_CN7c.md`).

**Jangan** sweep v3/T5 lagi tanpa hipotesis RE baru.

**Lanjut:** [NEXT_CN7c_2026-12-03.md](NEXT_CN7c_2026-12-03.md) (auth + RE wrap).

### 11.13 Runbook T16b (urutan wajib, satu terminal)

**Jangan:** jalankan dua `run_t5_tune` bersamaan; **jangan** `FnameLen` 4096/5000 (sudah gagal di §11.12).

| # | Apa | Perintah / cek |
|---|-----|----------------|
| 0 | UART capture ke `penumbra\da.log` | Nyalakan logger sebelum run |
| 1 | Tutup `antumbra` nyangkut | `Get-Process antumbra` → kalau ada tanpa COM, `Stop-Process -Name antumbra -Force` |
| 2 | Build **sekali** (optional jika exe baru) | `cd C:\CN7c\mt6878-cn7c\penumbra` lalu `cargo build -p antumbra` |
| 3 | Power-cycle HP | Vol− → colok USB → tunggu sampai bisa pilih DA / COM muncul |
| 4 | **Satu** run (foreground) | Lihat §11.13 perintah di bawah |
| 5 | Baca hasil host | Blok `================ HASIL T5 ================` → **Status** + **Run log** |
| 6 | Baca UART sesi AIO | Tail `da.log`: baris `ALLINONE` + `Download host file` |
| 7 | Power-cycle lagi | Wajib sebelum run berikutnya (fname lain) |

**Perintah run (pilih satu per sesi):**

```powershell
# Wajib: cwd = tooling (bukan penumbra) — atau pakai path penuh di bawah.
cd C:\CN7c\mt6878-cn7c\tooling

# P0 — baseline (nama ovf.bin), biarkan XX/abort aktif (tanpa -NoXx)
.\run_t5_tune.ps1 -ProbeMax -Oracle -Ladder 50
# Tanpa cd: & "C:\CN7c\mt6878-cn7c\tooling\run_t5_tune.ps1" -ProbeMax -Oracle -Ladder 50

# T16b — satu panjang filename aman (0/8/16); >16 butuh -AllowLongFname
.\run_t5_tune.ps1 -ProbeMax -Oracle -Ladder 50 -FnameLen 16
```

**Sweep bertahap** (Enter tiap baris = power-cycle):

```powershell
.\run_t5_fname_sweep.ps1 -Lengths 0,8,16
# Eksperimen T16 (bukan T5): .\run_t5_fname_sweep.ps1 -AllowLongFname -Lengths 0,32,64
```

**Interpretasi cepat**

| Host Status | UART setelah `Download host file:` | Arti |
|-------------|--------------------------------------|------|
| MISS_ALIVE | `Read host file failed: AAAA…` atau `ovf.bin` | **T16b OK** — sampai download; reg belum |
| AIO_OVERFLOW | `protocol buffer overflow` | **Kontrak read_host_file / probe terlalu awal**, bukan bukti heap overflow. Jangan `-NoXx`; pakai `ovf.bin`/FNAME_LEN<=16 dan biarkan XX/abort keluar dulu. |
| SET-HOST OK / Hit | (apapun) | **Menang** — stop, catat log |
| DA_DEAD | fault di log | Power-cycle, jangan lanjut sweep |

**Sudah selesai (jangan ulang):** T15 F/ROOT/ref; fname 4096/5000; XX/HOST_ERR/DeferErr timing sweep.

### 11.14 T16c — kembalikan UART `Read host file failed` (prioritas)

Hipotesis: **overflow** di UART = interaksi handshake AIO / nama file / probe **-Oracle** yang nyelip saat download; baseline lama = **`Read host file failed`** (teardown lebih informatif). Catatan: log `pkt 0xC0B` berarti **0xC0 byte + suffix unit `B`**, bukan 0xC0B byte — ukuran paket T5 sendiri kecil.

```powershell
# Tanpa oracle; XX/abort aktif supaya DA keluar dari read_host_file sebelum probe
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_tune.ps1" -ProbeMax -Ladder 50

# Jeda sebelum probe (stream selesai dulu; tetap tanpa -NoXx)
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_tune.ps1" -ProbeMax -Ladder 50 -PostStreamMs 800 -ProbeMs 1500

# Fname pendek — bukan shaping 4k (32+ di luar batas guard T5)
& "C:\CN7c\mt6878-cn7c\tooling\run_t5_tune.ps1" -ProbeMax -Ladder 50 -FnameLen 16
```

Setelah setiap run: bandingkan tail `da.log` — target **`Read host file failed:`** (bukan hanya overflow). Fname sweep pendek: `run_t5_fname_sweep.ps1 -Lengths 0,8,16` **tanpa** `-Oracle` di tune (hapus env oracle sebelum sweep).

**T13 — packet (basis XX/abort, tanpa `-NoXx`/`-HostErr`):** sweep `REPAIR_F_SIZE`, ladder, atau `HEAPBAIT_T5_GUARD=old` @ 0x50 hanya jika UART aman.

**T4–T6 — timing / abort** (rebuild dulu):

```powershell
cargo build -p antumbra --manifest-path ..\penumbra\Cargo.toml
.\run_t5_tune.ps1 -PreXxMs 1500                  # jeda 1.5s setelah stream, lalu XX
.\run_t5_tune.ps1 -ProbeMs 3000                  # jeda 3s sebelum probe
# -NoXx hanya untuk DA yang sudah mati; jangan untuk probe T5 hidup.
```

**Oracle:** `MISS_ALIVE` / `SET-HOST-INFO OK` / tetap `DA_DEAD` + no fault (catat + UART).

---

## 12. Rekonsiliasi run 02:37-03:15 (2026-12-03) - ref/link/root/C1/FIX DA + kontrol callback-ret

Bagian ini mencatat ulang hasil yang sebelumnya hanya ada di chat/log supaya tidak hilang. Sumber utama:

- `logs/run_heapbait_t5_2026-12-03_02-37-05.txt`
- `logs/run_heapbait_t5_2026-12-03_02-41-17.txt`
- `logs/run_heapbait_t5_2026-12-03_02-45-48.txt`
- `logs/run_heapbait_t5_2026-12-03_03-06-28.txt`
- `logs/run_heapbait_t5_2026-12-03_03-15-11.txt`
- `penumbra/da.log` (fault: baris 1478, 1784-1785, 2179, 2485)

### 12.1 Tabel hasil

| Waktu | Mode / konfig | DA | pkt | Host log | UART / fault | Kesimpulan |
|------:|---------------|----|-----|----------|--------------|------------|
| 02:37:05 | `link`, `reg=0x40002DA8`, `ladder=0x50`, `guard=true`, `nodes=1`, `root_size=0x68`, prefix `None` | default 2026-03-11 (**DA2 0x719F8**) | 0xA8B | stream OK -> drain `4B: ERR` -> probe **Timeout** | `PC=0x4000C6B8`, `FAR=0x1400000014000008`, `iss=0x44` | Guard `link` ditolak; `C1.next=0x403280C8` bukan free node valid. |
| 02:41:17 | `old`, `reg=0x40002DA8`, `root_size=0x20000` | default 2026-03-11 | 0xA8B | stream OK -> drain `4B: ERR`; run log berhenti | `heap_grow` + `ASSERT NULL != cmd` di `handler.c:76` (`da.log` 1784-1785) | Memperbesar root **tidak** menyuplai malloc sebelum callback; `free(root)` terjadi setelah callback. |
| 02:45:48 | `old`, `reg=0x40002DA8`, `c1_size=0x20000`, `root_size=0x68` | default 2026-03-11 | 0xA8B | stream OK -> drain `4B: ERR` -> probe **Timeout** | `PC=0x4000C7EC`, `FAR=0x40065C35`, `iss=0x61` (`da.log` 2179) | Memperbesar C1 membuat chunk besar, tetapi target free tetap korup. |
| 03:06:28 | `old`, `reg=0x40002DA8`, `c1_size=0x20000`, `root_size=0x68` | **FIX DA 2026-07-14** (**DA1 0xC9088**, **DA2 0x71A08**) | 0xA8B | stream OK -> drain `4B: ERR` -> probe **Timeout** | `PC=0x4000C7C0`, `FAR=0x40065C3D`, `iss=0x61` (`da.log` 2485) | Fault free-wrapper yang sama tetap muncul di FIX DA; target write bukan chunk heap. |
| 03:15:11 | `old`, **`reg=0x40002DA4`** (callback `mov w0,#0; ret`), `c1_size=0x20000`, `root_size=0x68` | **FIX DA 2026-07-14** | 0xA8B | stream OK -> drain `4B: ERR` -> drain `220B: <?xml ... CMD:E...`; run log berhenti | Tidak ada `data fault` baru di log run 03:15. Fault terakhir `0x4000C7C0` (`da.log` 2485) paling konsisten dengan run 03:06: 03:06 punya probe timeout, 03:15 berhenti sebelum probe. | Kontrol callback-ret **tidak sampai probe**; belum bisa disimpulkan apakah fault hilang. Berhenti/hang di drain. |

Catatan `ref`: paket ref 16 node (sekitar 02:20, `pkt=0x700B`) juga ditolak; fault yang tercatat untuk jalur ref adalah `PC=0x4000C860`, `FAR=0x1400000014000000`, `iss=0x4`. Ref 16 node yang diuji ulang pukul 05:14 memberi `MISS_ALIVE` tanpa fault, jadi hasil ref **tidak konsisten** dan bukan solusi CN7c.

### 12.2 Fakta yang dikoreksi / jangan diklaim

- Run **03:15** dengan callback-ret **tidak mencatat fault baru di log run-nya**. `da.log` hanya punya satu fault `PC=0x4000C7C0` (`da.log` 2485); itu paling konsisten dengan run **03:06** karena 03:06 lanjut ke probe timeout, sedangkan 03:15 berhenti di `drain 220B` sebelum probe. Ini inferensi urutan log, bukan bukti bahwa callback-ret bebas fault.
- `drain 4B: ERR` **bukan** Hit. Ini notifikasi teardown/abort, bukan bukti `reg_func1` jalan.
- `drain 220B: CMD:E...` **bukan** `CMD:END`; run berhenti/hang, jadi belum ada probe yang bermakna.
- `FAR=0x40065C3D` berarti chunk pointer yang dipakai `free()` adalah `0x40065C2D`, lalu write ke `[ptr+0x10]=0x40065C3D`. Alamat itu **unaligned** dan berada di area string/rodata, bukan chunk heap.
- `root_size=0x20000` memicu `heap_grow`/assert; `c1_size=0x20000` tidak menghilangkan korupsi target free. Keduanya bukan knob utama.
- `link` guard dengan `C1.next=0x403280C8` salah karena `0xC8` bukan free node nyata.
- `SET-HOST-INFO` -> `END(OK)` **belum pernah** tercapai. Jangan flash `vendor_boot_b` sampai oracle ini Hit.

### 12.3 Identitas FIX DA yang dipakai

- Path: `C:\CN7c\firmware\SPFlash_FIX_vendor_boot_b\download_agent\DA_BR.bin`
- Size: **1.289.292 byte**
- Build: **MTK_DA_v6_2026-07-14 10:23:54**
- SHA-256: `444231E96CAE68F16B464C57DA68B3ACCCB8AC4034852D3950944E050B547B2C`
- Sama dengan `da\stock\DA_BR_CN7c_stock.bin`; bukan DA yang sudah ditimpa.

### 12.4 Next move (belum dijalankan)

1. Power-cycle fisik setelah reset DA.
2. Ulangi satu run callback-ret dengan probe yang benar-benar dieksekusi setelah drain, lalu simpan log penuh. Tujuannya membedakan: (a) DA mati saat drain, atau (b) DA hidup tetapi probe tidak sempat dikirim.
3. Jika tidak ada fault baru tetapi probe tetap timeout, fokus ke **teardown/free-target**, bukan callback.
4. Jika fault `0x4000C7C0` muncul lagi, fokus ke asal pointer `0x40065C2D` (string/rodata) dan jalur `free(buf)` vs `free(root)`.
5. Jangan lanjut sweep offset/mode lain sebelum salah satu di atas jelas. **Jangan flash** sebelum `SET-HOST-INFO END(OK)`.

---

## 13. Perbaikan run 09:46-09:49 (2026-12-03) - guard source_file + InvalidAck

### 13.1 Fakta run terakhir

- `09:46:54`: `source_file_len=32`, stream terputus dengan `Invalid acknowledgement` sebelum probe.
- `09:48:33` dan `09:49:33`: `source_file_len=32`, host mencatat stream selesai, lalu probe `InvalidAck`; runner lama memberi status `MISS_ALIVE`.
- `da.log` baris 26972-26976: AIO masuk, lalu:
  - `Download host file:AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA`
  - `protocol buffer overflow.`
  - `USB error or buffer is too small to contain all data.`
- Tidak ada `Read host file failed`, tidak ada `data fault`, dan tidak ada `cmd_set_host_info` setelah baris 26976. Artinya T5 belum dieksekusi; `InvalidAck` bukan jawaban handler SET-HOST-INFO.
- Log run juga menunjukkan `skip drain (NO_XX)` lalu probe langsung. Probe dikirim saat DA masih di `read_host_file`, sehingga byte probe dapat dibaca sebagai data file -> `protocol buffer overflow` / `InvalidAck`.
- `source_file_len=32` bukan bukti penyebab `protocol buffer overflow`: string itu berasal dari kuota read `FUN_40035424`; nama file yang terlalu panjang punya pesan berbeda (`Dest XML file name buffer overflow`). Guard 16 tetap dipakai agar eksperimen T5 tidak tercampur shaping T16.

### 13.2 Perubahan kode

- `penumbra/core/src/exploit/heapbait_t5.rs`
  - `MAX_SAFE_SOURCE_FILE_LEN = 16`.
  - `aio_source_file()` sekarang mengembalikan `Result`: source_file >16 byte ditolak dengan pesan jelas, kecuali `HEAPBAIT_T5_ALLOW_LONG_FNAME=1` (eksperimen T16).
  - `Verdict::ProtocolDirty` ditambahkan untuk `InvalidAck`; non-race tidak lagi dianggap `MissAlive`, tetapi berhenti dengan error yang menyuruh power-cycle dan memakai nama pendek.
- `tooling/run_t5_tune.ps1`
  - `-FnameLen >16` ditolak sebelum run, kecuali `-AllowLongFname`.
  - `-NoXx` sekarang memberi peringatan: probe bisa masuk `read_host_file` bila DA masih hidup.
- `tooling/run_t5_fname_sweep.ps1`
  - Default aman `0,8,16`; length >16 membutuhkan `-AllowLongFname`.
  - Default **tidak** memakai `NoXx`; sweep mengirim `XX`/abort dulu supaya DA keluar dari `read_host_file` sebelum probe. `-NoXx` hanya untuk DA yang sudah mati.
- `tooling/run_t5_sweep_noxx.ps1`
  - Ditandai eksplisit sebagai skenario DA mati; jangan dipakai untuk probe T5 hidup.
- `tooling/run_heapbait_t5.ps1`
  - Status baru: `AIO_OVERFLOW` (protocol buffer overflow, T5 belum diuji) dan `PROTO_DIRTY` (InvalidAck, bukan MissAlive).

### 13.3 Baseline berikutnya

- Pakai `ovf.bin` (`-FnameLen 0`), bukan 32.
- Jangan pakai `-NoXx`; biarkan `XX`/drain mengeluarkan DA dari `read_host_file` sebelum probe.
- Target UART: `Download host file:ovf.bin` lalu `Read host file failed: ovf.bin` (bukan hanya `protocol buffer overflow`).
- Setelah itu baru probe SET-HOST-INFO; `OK` = Hit, `ERR!UNSUPPORTED` = DA hidup tanpa reg, `InvalidAck` = protokol kotor, `Timeout` = DA mati.
- Kalau `ovf.bin` masih overflow tanpa `NoXx`, penyebabnya bukan nama file; lanjut ke handshake/chunk AIO (`HEAP_READ_HOST_FILE_CN7c.md`).
- **Jangan flash** sebelum `SET-HOST-INFO END(OK)`.

### 13.4 Verifikasi

- `cargo test -p penumbra-mtk ... heapbait_t5`: **7 passed**.
- `cargo build -p antumbra`: sukses.
- Parser PowerShell untuk keempat script: OK.
---

## 14. Run 10:16 (2026-12-03) - `Read host file failed` bersih, tetapi loop DA keluar

### 14.1 Fakta run

Sumber: `logs/run_heapbait_t5_2026-12-03_10-16-56.txt`, `penumbra/da.log` baris 27260-27320, `logs/t5_latest.json`.

| Item | Nilai |
|------|-------|
| Konfig | `mode=repair`, `reg=0x40002DA8`, `ladder=["0x50"]`, `guard=true`, `nodes=1`, `c1_size=0x18`, `root_size=0x68`, `source_file_len=7` (`ovf.bin`), tanpa `-NoXx`, tanpa `-Oracle` |
| Packet | `pkt 0xC0B` = 0xC0 byte + unit `B` (bukan 0xC0B byte) |
| Host | stream chunked selesai -> drain `4B: ERR` -> drain `220B: <?xml ... CMD:E...` -> probe SET-HOST-INFO -> timeout |
| UART | `Download host file:ovf.bin` -> `Host notice error or user canceled.` -> `Read host file failed: ovf.bin.` -> `I'm alive` / `[PMIC]IsUsbCableIn 1` berulang |
| Fault | tidak ada `data fault` baru |
| Status runner | `DA_DEAD - sesi XML hilang (teardown/reset)` |

Ini **bukan** Hit: tidak ada `cmd_set_host_info` di `da.log`, dan probe tidak pernah masuk dispatcher. Tetapi ini juga **bukan** kegagalan AIO seperti run 09:49: `protocol buffer overflow` sudah hilang dan target UART `Read host file failed: ovf.bin` tercapai.

### 14.2 Sebab statis: registration tidak bisa dipakai setelah error

Dari `re/da2/da2/ghidra/decomp_0x4000BC78.c` (**stock 2026-07-14**; di live 142SP10 fungsi yang sama ada di **`0x4000BCA4`**):

- Handler `SECURITY-SET-ALLINONE-SIGNATURE` mengembalikan error setelah `read_host_file` gagal.
- `FUN_4000bc78` mengirim `CMD:ERROR` (END-RESP), lalu pada baris 197-199:
  `if ((iVar6 != -0x3ffefffd) && (iVar6 != 0)) { _DAT_40090120 = 3; }`
- Baris 222: `if ((iVar5 == 5) || (_DAT_40090120 != 1)) goto LAB_4000c1c0;` -> keluar loop, `_DAT_40090120 = 0`, DA berhenti/reset ke preloader.

Jadi callback `reg_func1` yang dipanggil dari `mxmlDelete` pada **error path** hanya mendaftarkan command ke tabel yang sebentar lagi dibuang. Probe setelah drain selalu terlambat. `reg_func1` mungkin sudah fire; itu tidak bisa dibedakan dari tidak fire hanya dengan probe timeout.

### 14.3 Perubahan eksperimen: chain-loop

Ditambahkan mode opt-in `HEAPBAIT_T5_CHAIN_LOOP=1` / `-ChainLoop`:

- root node (0x40328070) -> callback **`0x4000BCA4`** (`CMD_LOOP` live) dan `first_child` -> child node;
- child node (0x403280D8) -> callback `0x40002DA8` (`reg_func1`), `parent` -> root;
- `mxmlDelete(root)` menghancurkan child dulu (registrasi command), lalu root (loop rekursif). Loop rekursif menahan outer handler di dalam `mxmlDelete`, sehingga `_DAT_40090120=3` belum dieksekusi.
- `drain_abort` sudah meng-ack `CMD:START`; setelah itu probe SET-HOST-INFO dikirim ke loop rekursif.

Verifikasi unit: `cargo test -p penumbra-mtk heapbait_t5` -> **8 passed**; `cargo build -p antumbra` sukses.

### 14.4 Eksperimen berikutnya (belum dijalankan)

Power-cycle fisik, lalu satu run:

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
.\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop
```

Interpretasi:

- `Read host file failed: ovf.bin` lalu **START XML** (bukan langsung `CMD:ERROR`) = chain-loop/`0x4000BCA4` fire.
- Probe `END(OK)` = reg_func1 + loop berhasil; **baru** boleh lanjut uji flash.
- Probe `ERR!UNSUPPORTED` = loop hidup, tetapi reg_func1 tidak mendaftarkan command; cek heap/alloc registration.
- Tidak ada START, hanya `CMD:ERROR` + `I'm alive` = callback root/child tidak fire atau alignment 0x50 salah.
- `InvalidAck` = traversal child/parent atau handshake START tidak sinkron; jangan lanjut flash.

**Jangan flash `vendor_boot_b` sebelum `SET-HOST-INFO` mengembalikan `END(OK)`.**

---

## 15. Run chain-loop 10:30 (2026-12-03) - assert `handler.c:93 NULL != var`

### 15.1 Fakta run

Sumber: `logs/run_heapbait_t5_2026-12-03_10-30-04.txt`, `penumbra/da.log` baris 27609-27616.

| Item | Nilai |
|------|-------|
| Konfig | `mode=repair`, `reg=0x40002DA8`, `ladder=["0x50"]`, `guard=true`, `nodes=2`, `chain_loop=true`, `c1_size=0x18`, `root_size=0x68`, `source_file_len=7` (`ovf.bin`) |
| Packet | `pkt 0x168B` = 0x168 byte + unit `B` |
| Host | stream chunked selesai -> `drain 4B: ERR` -> proses berhenti; tidak ada klasifikasi/probe sukses |
| UART | `Download host file:ovf.bin` -> `Host notice error or user canceled.` -> `Read host file failed: ovf.bin.` -> `ASSERT FAILED ... handler.c:93: NULL != var` -> preloader `I'm alive.` |
| Fault | assert `handler.c:93 NULL != var` karena callback root salah alamat, **bukan** kegagalan malloc |
| Status | DA mati sebelum `START XML`; tidak ada `cmd_set_host_info`, tidak ada `END(OK)` |

`drain 4B: ERR` hanya sisa teardown/`CMD:ERROR`, **bukan Hit**. Callback root **terbukti dieksekusi**, tetapi alamatnya bukan command loop; child `reg_func1` belum bisa disimpulkan dari run ini (lihat 15.2).

### 15.2 Koreksi utama: `0x4000BC78` adalah blok assert, bukan command loop

Live DA2 142SP10 diekstrak dari `DA_BR.bin` firmware 2026-03-11 pada offset file `0xC8044`, panjang `0x719F8`. Disasm live menunjukkan:

```text
0x4000BC74  mov  x30, x21
0x4000BC78  adrp x1, #0x40054000        ; file/assert strings
0x4000BC7C  add  x1, x1, #0x6e0
0x4000BC80  adrp x2, #0x40057000
0x4000BC84  add  x2, x2, #0x914
0x4000BC88  adrp x4, #0x40057000
0x4000BC8C  add  x4, x4, #0x9f6         ; "NULL != var"
0x4000BC90  xpaclri
0x4000BC94  mov  x0, x30
0x4000BC98  mov  w3, #0x5d             ; line 93
0x4000BC9C  bl   0x40009f78            ; assert
0x4000BCA0  b    .                      ; tidak kembali
0x4000BCA4  stp  x29, x30, [sp, #-0x60]! ; <-- command loop live
```

`main` memanggil:

```text
0x40002694  bl 0x4000301C   ; reg_func2
0x40002698  bl 0x4000BCA4   ; cmd_loop live
```

Jadi run 10:30 memakai root callback **`0x4000BC78`**, yang bukan command loop. Callback itu masuk tepat ke blok assert `handler.c:93`; `w3=0x5d` di-set oleh blok assert itu sendiri. Assert ini **bukan** bukti `malloc(0x20)` gagal dan **bukan** bukti heap registrasi habis.

`FUN_4000BBF4` (live `0x4000BBF4`) memang punya branch `malloc(0x20) == NULL` menuju line 93, tetapi run 10:30 tidak masuk lewat prolog fungsi itu. Ia masuk langsung dari `blr` callback ke alamat `0x4000BC78`.

**Konstanta live sudah dikoreksi:** `CMD_LOOP = 0x4000BCA4` di `heapbait_t5.rs`. Alamat `0x4000BC78` adalah stock 2026-07-14; live bergeser **+0x2C** bersama `FUN_4000BBF4`.

### 15.3 Layout chain-loop lama

Packet chain-loop lama menaruh terminator `0x40` di antara child dan F:

```text
root(0x68) -> child(0x68) -> terminator(0x40) -> F(0x10000)
```

Perbaikan `term_len = 0` untuk `chain_loop + repair` tetap benar supaya F tepat di `child + 0x68` (`0x40328130`) dan tidak ada chunk perantara. Packet chain-loop repair menjadi `0x128B`.

Tetapi perbaikan ini **bukan** penyebab assert 10:30. Assert 10:30 berasal dari alamat callback root yang salah (15.2). Jangan memakai assert line 93 sebagai indikator heap/free-list sebelum alamat callback diverifikasi.

### 15.4 Marker 10:48: callback type-5 terbukti tercapai

Run `10:48:08` memakai `-Marker` (`nodes=1`, `reg=0x4000A060`, gate string `0x4005499A`, repair, `pkt 0xC0B`). UART:

```text
Read host file failed: ovf.bin.
Stack corruption detected
Backtrace[0]: 0x4000a088
ASSERT FAILED at (.../stack_protector.c:36): 0
I'm alive.
```

`0x4000A088` berada **di dalam logger `FUN_4000A060`** (`ldr x8,[x8,#0xa68]`, canary logger). Ini bukti bahwa fake type-5 `blr [node+0x38]` benar-benar dieksekusi. Logger kemudian gagal di stack-protector sebelum sempat mencetak baris telanjang `CMD:WRITE-PARTITION`.

Konsekuensi interpretasi:

- **Tidak adanya baris marker tercetak bukan bukti callback tidak tercapai.** Marker run justru membuktikan reachability.
- Root alignment `hdr_off=0x50` dan asumsi root `0x40328070` konsisten dengan reachability ini.
- Jangan ulangi `-Marker` sebagai oracle cetak; logger tidak aman dipanggil dari konteks ini. Gunakan chain yang sudah dikoreksi + probe `SET-HOST-INFO`.

### 15.5 Verifikasi

- `CMD_LOOP` live = `0x4000BCA4`; `0x4000BC78` hanya blok assert line 93.
- `cargo test -p penumbra-mtk heapbait_t5` -> **8 passed**.
- `cargo build -p antumbra` -> sukses.
- Parser `run_t5_tune.ps1` dan `run_heapbait_t5.ps1` -> OK.

### 15.6 Langkah berikutnya

Power-cycle fisik, lalu **satu** run chain-loop yang sudah dikoreksi:

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
.\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop
```

Log runner harus memuat:

```text
[HeapBait T5] chain-loop: child=0x40002DA8 (reg_func1), root=0x4000BCA4 (live cmd_loop 0x4000BCA4)
```

Interpretasi:

- UART `Read host file failed: ovf.bin.` lalu **tidak ada assert line 93**; probe `END(OK)` = `reg_func1` + nested loop berhasil. **Baru** boleh lanjut uji `WRITE-PARTITION`.
- Probe `ERR!UNSUPPORTED` = nested loop hidup, tetapi `reg_func1` belum terdaftar/daftar ter-reset; cek heap registrasi, bukan alignment.
- `handler.c:71/76 NULL != cmd` = malloc command gagal saat `reg_func1`; fokus ukuran/posisi free chunk, bukan callback.
- `handler.c:93 NULL != var` muncul lagi = masih ada jalur yang memanggil `0x4000BC78`; periksa binary/konstanta, **bukan** langsung menyalahkan malloc.
- Timeout / `CMD:ERROR` / `I'm alive` tanpa probe = nested loop tidak hidup atau sudah keluar sebelum probe.
- `drain 4B: ERR` tetap **bukan** Hit.

**Jangan flash `vendor_boot_b` sebelum `SET-HOST-INFO` mengembalikan `END(OK)`.**

---

## 16. Alur live 142SP10 yang benar (pegangan interpretasi)

Sumber: `DA_BR.bin` firmware `SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1`, SHA-256 `E02F3577...CFF072`; DA2 live offset `0xC8044`, panjang `0x719F8`; disasm langsung, bukan decomp stock.

### 16.1 Peta fungsi live

| Fungsi | Alamat live | Bukti |
|--------|------------:|-------|
| `main` | `0x40002634` | memanggil `reg_func2` lalu `cmd_loop` |
| `reg_func2` | `0x4000301C` | daftar command boot + `DA.SLA` |
| `reg_func1` | `0x40002DA8` | hanya dipanggil handler `0x40008A30` |
| `cmd_loop` | **`0x4000BCA4`** | `bl` dari `0x40002698` |
| `ALLINONE-SIGNATURE` handler | `0x40008654` | command yang dipakai T5 |
| `read_host_file` | `0x40035C1C` | dipanggil `0x400086F8`/`0x40008708` |
| `mxmlDelete` | `0x400136F8` | error path `0x4000875C` |
| type-5 `blr` | `0x40013854` | `ldr x0,[x19,#0x30]; ldr x8,[x19,#0x38]; blr x8` |
| register command | `0x4000BB30` | alloc `0x28`, prepend ke list |
| register var | `0x4000BBF4` | blok assert line 93 di `0x4000BC78` |

### 16.2 Alur T5 aktual

1. Boot DA2: `main` menjalankan `reg_func2` (command boot) lalu `cmd_loop` `0x4000BCA4`.
2. Host mengirim `SECURITY-SET-ALLINONE-SIGNATURE`; handler live `0x40008654` memanggil `read_host_file` `0x40035C1C`.
3. `read_host_file` memakai wrap size untuk `calloc(1,1)` dan membaca stream T5. Host mengirim `XX`/abort; fungsi mengembalikan error.
4. Error path handler `0x40008654`:
   - `0x400087A8` log error;
   - `0x400087BC` `free(buf)` (`0x4000C4A0` -> `0x4000C7E0`);
   - `0x4000875C` `mxmlDelete(tree)` `0x400136F8`.
5. `mxmlDelete` menelusuri child lebih dulu, memanggil type-5 `0x40013854` pada node palsu.
6. Callback child `reg_func1` `0x40002DA8` mendaftarkan 22 command lewat `0x4000BB30`, termasuk:
   - `CMD:SET-HOST-INFO` -> handler `0x40003518`;
   - `CMD:WRITE-PARTITION` -> handler `0x4000367C`.
7. Callback root `cmd_loop` `0x4000BCA4` mulai loop rekursif; outer handler masih tertahan di dalam `mxmlDelete`, jadi belum mengirim `CMD:ERROR`/reset.
8. Probe `SET-HOST-INFO` harus dijawab `END(OK)`. Setelah itu `WRITE-PARTITION vendor_boot_b` dapat diuji.

### 16.3 Batas bukti

- Reachability type-5: **terbukti** dari marker run 10:48 (PC logger `0x4000A088`), bukan dari tebakan.
- `reg_func1` sukses mendaftarkan command: **terbukti** 2026-12-03 14:44 — probe `SET-HOST-INFO` `END(OK)` (lihat §17).
- `WRITE-PARTITION` tetap punya gate `dl_forbidden`; registrasi command saja bukan izin flash. Uji hanya `vendor_boot_b`, jangan partisi sensitif.
- Jangan memakai `0x4000BC78` sebagai command loop untuk build live 142SP10.

---

## 17. Flash setelah HIT: repair F besar (2026-12-03 malam)

### 17.1 Koreksi penyebab timeout

Run `13:47:16` / `13:52:53` sudah HIT dan sudah mengirim
`WRITE CMD:DOWNLOAD-FILE mulai (0x4000000 byte)`, lalu host mengirim
ACK + size dan menunggu ACK DA. Yang timeout adalah **ACK DA setelah size**,
bukan transfer 64 MiB (transfer belum mulai). Ini bukan fault
`0x4000C67C` yang selama ini dikutip dari jalur classic.

Urutan live setelah host mengirim size:

1. `WRITE-PARTITION` handler live memanggil `FUN_4003599C` (kirim
   `CMD:DOWNLOAD-FILE`, baca jawaban host).
2. Host mengirim ACK + size `0x4000000`.
3. DA masuk `FUN_4003BBE8` (stock `0x4003BBBC`), membuat thread
   `write_storage_proc`:
   - `malloc(0x2C8)` untuk struktur thread (`0x4000D1EC`),
   - `malloc(0x10000)` untuk stack thread (`0x4000D25C`),
   lalu mulai download.
4. ACK DA baru dikirim setelah setup thread/buffer ini.

Alokasi `0x2C8 + 0x10000` itu dilayani dari sisa chunk repair F. Dengan
`F=0x10000`, `reg_func1` (22 command, ~`0x4D0`) + parse XML
`WRITE-PARTITION` sudah menghabiskan F; sisa < `0x10000`, sehingga malloc
jatuh ke `heap_grow` / free-list yang sudah dirusak exploit. DA tidak
pernah mengirim ACK, host timeout 90 s.

### 17.2 Perbaikan: ukuran F dari image

`repair_f_size()` (`penumbra/core/src/exploit/heapbait_t5.rs`):

- `HEAPBAIT_T5_REPAIR_F_SIZE` eksplisit selalu menang (dipakai
  `run_t5_tune.ps1 -RepairFSize`).
- Jika `HEAPBAIT_FLASH_FORCE=1` dan `HEAPBAIT_FLASH_IMG` ada:
  `F = size(image) + 2 MiB`, align 4 KiB, dan log
  `[HeapBait T5] repair F auto 0x...`.

Untuk image 64 MiB: `F = 0x4200000`. Setelah command + XML, sisa ~66 MiB
cukup untuk thread stack `0x10000`, packet buffer, dan (kalau DA
mem-buffer file) seluruh 64 MiB. Buffer hasil alokasi mulai di
~`0x40328xxx` dan berakhir ~`0x4072Cxxx`, di dalam region yang sudah
terbukti termap (classic 83 MiB: `0x40328020..0x40827D54`).

Catatan: `F` hanya perlu >= request + headroom. Alamat split remainder
ditentukan request (buffer_end), bukan F, jadi F besar tidak menambah
alamat yang disentuh.

Perhitungan kasar (21 command sisa setelah chunk C0, 0x38/command):

| F | sisa setelah command | butuh thread `0x2C8+0x10000` | hasil |
|---:|---:|---:|---|
| `0x10000` | `0xFB68` | `0x102C8` | **gagal** (masih kurang) |
| `0x4200000` | `0x41FFB68` | `0x102C8` | **OK** (+ sisa untuk XML/buffer) |

### 17.3 Cara jalan

Step 1 - validasi HIT + F besar, **tanpa flash**:

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
.\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop -RepairFSize 0x4200000
```

Harapan: HIT `SET-HOST-INFO OK`, log `f_sz=0x4200000`, tidak ada
`inline flash` (karena `HEAPBAIT_FLASH_FORCE` tidak diset).

Step 2 - flash sengaja (hanya `vendor_boot_b`):

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
.\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop -ForceFlash
```

`-ForceFlash` menyalakan `HEAPBAIT_FLASH_FORCE=1`; F dihitung otomatis
dari image. Bisa juga eksplisit:
`-ForceFlash -RepairFSize 0x4200000`.

Harapan log: `repair F auto 0x4200000` (atau `f_sz=0x4200000`),
`DOWNLOAD-FILE` dapat ACK, transfer 64 MiB, `WRITE-PARTITION` selesai,
lalu verifikasi SHA-256 image.

Setelah inline flash sukses, `HEAPBAIT_INLINE_FLASH_OK=1` membuat
`skip_cli_download_after_t5()` melewati flash CLI kedua (fix 2026-12-03
malam: cek ini sekarang didahulukan sebelum `HEAPBAIT_FLASH_FORCE`).
Kalau inline gagal, CLI tetap mencoba sekali lagi sebagai fallback.

### 17.4 Kalau masih gagal

- Pastikan log menampilkan `repair F auto` / `f_sz=0x4200000`; kalau
  masih `0x10000`, env `HEAPBAIT_FLASH_IMG` tidak terbaca.
- Coba F lebih besar: `-RepairFSize 0x8000000` (128 MiB). Split header
  tetap di buffer_end (mapped). Jangan melebihi `0x10000000`.
- Kalau tetap timeout di ACK setelah size, coba naikkan idle timeout
  (default 90 s): set `$env:HEAPBAIT_WRITE_IDLE_SEC="300"` sebelum run,
  untuk memisahkan setup lambat dari DA mati.
- Kalau DA fault: catat PC/FAR dan state free-list. Kalau UART sudah
  menunjukkan erase `vendor_boot_b`, jangan ulang erase tanpa perlu.
- Jangan pakai F kecil (`0x10000`) untuk jalur flash; itu hanya untuk
  HIT/probe.

### 17.5 Keselamatan

- Target tetap hanya `vendor_boot_b`; jangan partisi boot/sensitive lain.
- `HEAPBAIT_FLASH_FORCE=1` melewati `skip_risky_post_hit_flash()`;
  jalankan hanya kalau Step 1 sudah HIT dan device siap di-reflash ulang.
- Stock image: `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`
  (64 MiB).

### 17.6 Run 19:51 - `source_file` kosong + fault `0x4000C67C`

Run `19:51:41` memakai F auto `0x4200000` dan tetap timeout di ACK
`DOWNLOAD-FILE`; setelah host fallback ke CLI, DA fault:

```
PC=0x4000c67c FAR=0x1400000014000000
```

`da.log` menunjukkan urutan yang berbeda dari teori thread malloc:

```
Erase [vendor_boot_b] At[0x6c200000] Len[0x4000000]
Host file system OP: EXISTS vendor_boot_b.sig
get verified image name failed but could use original name.
Host file system OP: EXISTS null
Download [vendor_boot_b] with file:
Invalid parameters, src xml file name is null or len is 0.
I'm alive.
[PMIC]IsUsbCableIn 1
initial_chksum_info: prepare for checksum.
data fault: PC at 0x4000c67c, FAR 0x1400000014000000
```

Interpretasi:

1. Handler `CMD:WRITE-PARTITION` sudah mem-parse `partition` dan
   `source_file` dengan benar (kalau tidak, ia berhenti di
   `Required XML node path not found`).
2. `FUN_40038768` berhasil membuat `vendor_boot_b.sig` dari
   `source_file`; jadi string `source_file` **tidak** null saat parse.
3. `.sig` tidak ada di host, jadi DA jatuh ke nama asli. Fungsi nama
   asli (`FUN_4003868C`, menambah `-verified`) mengembalikan null;
   DA memakai pointer `source_file` mentah.
4. Setelah erase + beberapa `FILE-SYS-OPERATION`, pointer mentah itu
   sudah menunjuk string kosong (`EXISTS null`, `with file:` kosong).
   Ini bug DA2 stock: pointer XML dipakai setelah buffer XML/erase
   dipakai ulang.
5. `FUN_4003599C` menolak nama kosong, tetapi thread checksum/erase
   sudah berjalan dan malloc-nya menabrak free-list yang berisi pola
   lama `0x1400...` (sled classic), sehingga fault di `0x4000C67C`.

Jadi `F auto` besar saja tidak cukup: DA tidak pernah sampai ke
download thread yang butuh F itu. Perbaikan yang dicoba sekarang:
**lewati erase** dengan `<pre_erase>NO</pre_erase>` supaya buffer XML
tidak ditimpa sebelum pointer `source_file` dipakai. Partisi sudah
ter-erase pada run sebelumnya (log `Erase ... Len[0x4000000]` selesai),
jadi satu write tanpa erase aman untuk percobaan ini.

Perubahan kode:

- `penumbra/core/src/da/xml/cmd.rs`: `WritePartition` punya field
  `pre_erase` default `YES` dan method `with_pre_erase`.
- `penumbra/core/src/da/xml/flash.rs`: `write_partition` membaca env
  `HEAPBAIT_PRE_ERASE`; nilai `NO` mengirim `pre_erase=NO`.
- `tooling/run_t5_tune.ps1`: `-ForceFlash` otomatis set
  `HEAPBAIT_PRE_ERASE=NO` (dan membersihkan env lama).

Harapan run berikutnya:

- `da.log` **tidak** lagi menampilkan `Erase [vendor_boot_b]` di awal.
- `Download [vendor_boot_b] with file:vendor_boot_b.bin` (nama terisi).
- DA mengirim ACK `DOWNLOAD-FILE`; host mulai transfer 64 MiB.
- Tidak ada fault `0x4000C67C` sebelum ACK.

Kalau nama masih kosong walau erase dilewati, berarti buffer XML
ditimpa oleh `FILE-SYS-OPERATION` pertama. Langkah berikutnya: paksa
DA memakai jalur `.sig` yang sudah disalin ke global (`0x40096320`)
atau kirim `source_file` yang sudah ada di host sebagai `.sig`; jangan
mengulang erase berkali-kali.

---

## 17.7 Rampatch rebuild-list (2026-12-03 malam)

Run `21:50:36` memakai stub merge-prev (`0x4000C884 = 0x1400000D`)
tetap fault `PC=0x4000C67C FAR=0x1400000014000000`. Karena
`SET-HOST-INFO OK`, callback stub terbukti dieksekusi (kalau heap NX,
`reg_func1` tidak akan terdaftar). Jadi patch merge-prev saja bukan
akar masalah.

Temuan penting: `FUN_40035BF0` memanggil `free(buf)` **sebelum**
`mxmlDelete(tree)`. Artinya saat stub T5 jalan, free-list sudah
terlanjur rusak oleh `free(buf)`. Urutan di DA:

1. `read_host_file` gagal (`ovf.bin`) -> `free(buf)` (merge C0/C1/F).
2. `mxmlDelete(tree)` -> type-5 callback -> stub.
3. `SET-HOST-INFO` (reg_func1) -> `WRITE-PARTITION` -> checksum malloc.

Perbaikan baru (live, tanpa ubah DA file):

| Lokasi | Isi | Fungsi |
|--------|-----|--------|
| `0x40328040` | stub1 32 byte | tulis `F.prev=F.next=SENT`, `F.size=f_size`, `sentinel.prev/head=F`, `b 0x403280B0` |
| `0x403280B0` | stub2 20 byte | `F.size=x11`, `stp x10,x10,[SENT]`, siapkan `x12=0x1400001B`, `b 0x40328118` |
| `0x40328118` | stub3 16 byte | `*(u32*)0x4000C880 = 0x1400001B`, `b reg_func1` |

`0x4000C880` semula `b.eq 0x4000C8B8` (`0x540001C0`). Diubah jadi
`b 0x4000C8EC` (`0x1400001B`) sehingga merge-prev **dan** merge-next
dilewati untuk semua free setelah callback. Rebuild-list membuang
chunk lama yang rusak dan menjadikan F satu-satunya free chunk, jadi
malloc checksum 64 MiB mengambil ruang dari F (bukan heap-grow).

Stub memakai `b` (bukan `bl`), `x30` tetap return address
`mxmlDestroyNode`; reg_func1 kembali normal. Region stub:
C1 payload `0x40328040..0x40328060` (32B), root+0x40 `0x403280B0`
(20B), child+0x40 `0x40328118` (16B), F header `0x40328130`.

Unit test `chain_loop_rampatch_layout` mengunci byte ketiga stub
(9 test `heapbait_t5` lulus). Verifikasi live objdump da2:
`0x4000C880=0x540001C0`, target `0x4000C8EC`, `reg_func1=0x40002DA8`.

### 17.8 Koreksi run 22:12 - malloc checksum cuma 0xA0, chunk node 0x68

Run `22:12:43` masih `PC=0x4000C67C FAR=0x1400000014000000`. Fault
terjadi di `initial_chksum_info` (0x400026A8): `FUN_4000C3F4(1,0xA0)`
-> `malloc(0xA0)`, **bukan** 64 MiB. Jadi chunk yang dipilih malloc
cukup `>= 0xA0`, dan chunk itu punya `next=0x1400000014000000`.

Dua chunk palsu berukuran `0x68`; kalau merge-prev/next tetap jalan
(patch kode tidak efektif karena I-cache), root+child bisa jadi chunk
`0xD0` yang **lolos** filter 0xA0. Karena itu ukuran chunk node
saat `rampatch` diubah ke **`0x18`**:

- `root+0x18 != child`, `child+0x18 != F`, jadi merge adjacency
  tidak pernah cocok walau patch kode gagal.
- malloc 0xA0 melewati node 0x18 dan memakai remainder F yang valid.

Kode: `heapbait_t5.rs` baris `let chunk_size = if rampatch { 0x18 }`.
Test `chain_loop_rampatch_layout` juga mengunci offset `+0x48` dan
`+0xB0` = `0x18`.
