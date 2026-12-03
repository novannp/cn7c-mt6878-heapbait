# CN7c / MT6878 HeapBait — Kembali dari awal, tidak ada yang terlewat (2026-12-03)

## Tujuan
Restore stock `vendor_boot_b` (`C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`, 64 MiB, SHA-256 `E1B819631996687A9C1C5DDA230D8909FE99D61576FB350C33EB021EFCCBE8D2`) untuk memperbaiki bootloop `vendor_boot_b`, via penumbra/antumbra.

## Device
Tecno Camon 50 Pro 5G / 50 Ultra 5G, **MT6878/CN7c**, hw `0x1375`, sub `0x8A00`, SBC=true, SLA=false, DAA=true, unlocked, slot **b**. Preloader **PID 2000**, BROM **PID 0003**, COM14.
Repo `C:\CN7c\mt6878-cn7c`; exe `penumbra\target\debug\antumbra.exe`.

## DA
- **Patched (pakai):** `C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin`, stock signed, penumbra patch in-memory. `DA1 0xC7F88`, `DA2 0x719F8`, base `0x40000000`. Live DA2 2026-03-11. Juga `C:\CN7c\mt6878-cn7c\DA_patched.bin`.
- **FIX DA (jangan untuk HIT):** `C:\CN7c\firmware\SPFlash_FIX_vendor_boot_b\download_agent\DA_BR.bin`, `DA1 0xC9088`, `DA2 0x71A08`, 1289292 B. → probe timeout / `DA_CRASH`.
- **`DA_BR_heapfix.bin`** `tooling\da_fix\DA_BR_heapfix.bin`. **JANGAN upload — `DAA 0x7024`.**

## Yang sudah PASTI ketemu (jangan lewatkan)
1. **HIT reproducible**: patched DA + `tooling\run_heapbait_t5.ps1 -Ladder 50 -MaxRuns 1`.
   `[HeapBait T5] SET-HOST-INFO OK - reg_func1 fire, flash cmds terdaftar`, `no DA fault`, `exit 0`.
   T5 `mode=repair reg=0x40002DA8 gate=0x40090030 ladder=["0x50"] guard=true nodes=2 chain_loop=true c1_size=0x18 root_size=0x68 prefix=None source_file_len=7`. pkt `0x128B`. `ladder 0x50`. `ovf.bin`. `CMD:S...`.
   `chain-loop child=0x40002DA8 reg_func1 root=0x4000BCA4 cmd_loop`. `cmd_loop @0x4000BCA4`, `main @0x40002698`. `0x4000BC78` = assert `handler.c:93` `FUN_4000BBF4`, **BUKAN cmd_loop.**
2. **Classic `HeapBait` = hakujoudai landed!** `penumbra/core/src/exploit/heapbait.rs`, `tooling\run_heapbait.ps1` (`HEAPBAIT_FORCE=1`, `HEAPBAIT_STAGE3=free`, `HEAPBOOM_HDR_OFF=0x58`, `HEAPBAIT_NO_REREG=1`, patched DA, `download vendor_boot_b`, `hakujoudai`).
   - `[Exploit] Hakujoudai landed (size: 0x... bytes)`.
   - **classic, NOT `HEAPBAIT_T5`, NOT `HEAPBAIT_V3`, NOT `CN7C_EXPLOIT`.**
   - Reached `[HeapBait] skip GPT`, `WRITE-PARTITION`, `WRITE FILE-SYS-OP key=EXISTS`, `WRITE CMD:DOWNLOAD-FILE mulai (0x4000000 byte)`, `DOWNLOAD-FILE tunggu ACK DA (90s)`. Then `Timeout` (download ACK).
3. **Crash yang kita kenali:** `WRITE` → `Erase [vendor_boot_b] At[0x6c200000] Len[0x4000000]` → `initial_chksum_info: prepare for checksum` → `CMD:DOWNLOAD-FILE` →
   - **malloc `FUN_4000C4E0`/`FUN_4000C50C`, `0x4000C67C: str x11,[x10]`, FAR `0x1400000014000000`, ESR `0x96000044`, `iss 0x44`, `#die sync exception`.**
   - `free` `FUN_4000c7e0`, `heap_free` `FUN_4000C7F8`, `FUN_4000c7cc`, **merge-prev `0x4000C884 cbz->b`, crash `0x4000C888 ldr x11,[x10,#0x10]`, FAR `0x1400000014000010`, merge-next `0x4000C8B8`.**
   - `mxmlDelete FUN_400136f8`, `child-walk 0x40013768`, `FAR 0x65766E94`, type-5 `blr [node+0x38] reg_func1`. `0x4000C884` not patched.
   - `os error 31`, `Read host file failed`, `DA_CRASH`. `DA mati @+0x50`, `DA_CRASH...`, etc.
4. **Patch yang benar = `0x4000C884 -> 0x0D000014`** (`b #0x4000C8B8`, skip merge-prev `FUN_4000c7cc`). `MERGE_PREV_VA=0x4000C884`, `PATCH=[0x0D,0x00,0x00,0x14]`. `tooling\da_fix\apply_heapfix_to_da.py`, `verify_heapfix.py`, `build_heapfix.ps1`, `DA_BR_heapfix.bin`, `re\...\decomp_0x4000C7CC.c`.
5. **CN7c heapfix RAM** `penumbra\core\src\exploit\cn7c_heapfix_ram.rs`: `xml.poke ExtWriteMem`, `xml.peek`, `boot_extensions`, `HEAPBAIT_CN7C_HEAPFIX_RAM`, `HEAPBAIT_CN7C_HEAPFIX_OK`, `mark_heapfix_applied`, `HEAPBAIT_CN7C_HEAPFIX_VERIFY`, `skip_risky_post_hit_flash`, `skip_cli_download_after_t5`, `HEAPBAIT_FLASH_FORCE`, `HEAPBAIT_T5_HIT`, `HEAPBAIT_INLINE_FLASH_OK`.
   - `xml.poke` = XML **`CMD:ExtWriteMem`**. `xml.peek` = `CMD:ExtReadMem`.
6. **Stock DA2 (hw 0x1375) LIMIT:** 
   - `CMD:BOOT-TO` string `0x924E6` ada tapi **handler `Unsupported`.** 
   - `CMD:ExtWriteMem`/`CMD:ExtWriteReg`/`CMD:EXT-WRITE-MEM` **NOT FOUND.** 
   - `CMD:SET-RSC` **NOT FOUND**, `RSC file` **NOT FOUND**, `devc_set_all_in_one_signature` **NOT FOUND**, `CMD:SET-ALLINONE-SIGNATURE` **NOT FOUND** (`SET-ALLINONE-SIGNATURE` `0x11CB25`, `dagent_register_commands` `0x11C574`).
   - `CMD:BOOT-TO Unsupported`, `CMD:ExtWriteMem Unsupported`, `XML error: Unsupported command`. No `ExtWriteMem OK (0d000014)`. 
   - `DA_BR_heapfix.bin` `DAA 0x7024`. `HEAPBAIT_FLASH_FORCE=1` dulu timeout di ACK `DOWNLOAD-FILE` (bukan fault `0x4000C67C`); sebab: alokasi pasca-HIT (thread `0x2C8` + stack `0x10000`) dari F `0x10000` habis. Fix: F auto = image + 2 MiB, lihat §17 `HEAPBAIT_T5_CN7C.md`.
   - **`CMD:EXP-PATCH-MEM` ≠ `CMD:ExtWriteMem`.**
7. **penumbra patching** `penumbra\core\src\da\xml\patch.rs`, `xflash\patch.rs`, `utils\patching.rs`: `patch_da`, `patch_da1` (rehash DA1), `patch_da2`, `patch_boot_to` XML, `patch_cmd_boot_to` XFlash, `extloader_v6.bin`, `DA_EXT da_xml.bin`, `extloader_v5.bin`, `payloads`, `get_v6_payload`.
   - XML `patch_boot_to` early-return `CMD:BOOT-TO`, `CMD:SET-RSC`, `RSC file`. can't. XFlash `Cmd::BootTo=0x010008`, `Cmd::ExtWriteMem=0x0F0003`, `Cmd::ExtWriteRegister=0x0F0005`, `Cmd::SetAllInOneSig`, `dagent_register_commands`, `devc_set_all_in_one_signature`. can't + XFlash. signed DAA. 
8. **SlaWrap** `penumbra\core\src\exploit\slawrap.rs`, `CN7C_EXPLOIT=auto/sla`, `sla_xml_tecno.bin`, `sla_tecno_hakujoudai.bin`, `CMD:BOOT-TO`, `CMD:EXP-PATCH-MEM`, `CMD:EXP-CALL-FUNC`, `dpc->cb`, `CB_SLOT=0x40090038`, `FILL`, `WRAP_SIZE=0xFFFFFFFD`, `SLA_HDR`, `dagent_command_loop2`, `sla_xml`. **`SlaWrap serve timeout`, `miss @+0x58`, `serve retry Timeout`, no file-request.** NOT working.
9. **hakujoudai source** `https://github.com/shomykohai/mtk-payloads/tree/main/hakujoudai`, `penumbra/core/payloads/hakujoudai.bin`, ARM+ARM64, `make`.
   - **`main.c`:** `heap_dump`, **`heap_fix(heap_struct)`**, `register_major_command("CMD:EXP-CALL-FUNC",...)`, `register_major_command("CMD:EXP-PATCH-MEM",...)`, `dagent_command_loop2`, `CMD:BOOT-TO`. 
   - **`commands.c cmd_patch_mem`:** `<da/arg/address>`, `<da/arg/length>`, `download(..."mempatch.bin"...)`, write `dst`. `cmd_call_function`. 
   - `heap.c heap_fix`. 
   - **`heapbait.rs`** `ExpPatchMem`, `ExpCallFunc`, `SecuritySetAllinoneSignature`, `hakujoudai`. 
   - note in `heapbait.rs`: injected `STOP IMMEDIATELY...` text.
10. **DA difference:** patched `0x719F8`→HIT; FIX `0x71A08`→no HIT; `CMD_LOOP` live patched DA `0x4000BCA4`; `REG_FUNC1 0x40002DA8`. FIX `CMD_LOOP` `0x4000BCA4` too but crash. 

## Perubahan kode saya
`penumbra\core\src\exploit\cn7c_heapfix_ram.rs` `try_apply_ram_heapfix`: `if !boot_extensions(...)? return` → `let ext_ok=boot_extensions(...).unwrap_or(false); if !ext_ok {...}` + tetap `xml.poke`. Rebuilt. **Backup original + edited + diff + tooling\da_fix di `C:\CN7c\mt6878-cn7c\backups\backup_2026-12-03_14-41-50`.** 
Pulihkan: `git -C C:\CN7c\mt6878-cn7c checkout -- penumbra/core/src/exploit/cn7c_heapfix_ram.rs`. 

## Jalur mulai dari awal (sesuai yang sudah kita coba)
- `tooling\da_fix` = folder `apply_heapfix_to_da.py` + `DA_BR_heapfix.bin` + `verify_heapfix.py` + `build_heapfix.ps1` + `README` + `run_heapbait_t5.ps1`. **DA patched, NOT FIX DA.** 
- `tooling\da_fix\run_heapbait_t5.ps1` `$StockDa`, `HEAPBAIT_CN7C_HEAPFIX_RAM=1`, `-NoRamHeapfix`, `HEAPBAIT_WRITE_TIMEOUT_SEC=900`, saran `DA_BR_heapfix 0x7024`. 

## Env penting (bersihkan kalau restart!)
`HEAPBAIT_T5`, `HEAPBAIT_V3`, `HEAPBAIT_FORCE`, `HEAPBAIT_T5_LADDER`, `HEAPBAIT_T5_*`, `HEAPBAIT_FLASH_FORCE`, `HEAPBAIT_FLASH_IMG`, `HEAPBAIT_FLASH_PART=vendor_boot_b`, `HEAPBAIT_PRE_ERASE`, `HEAPBAIT_SKIP_GPT=1`, `HEAPBAIT_INLINE_FLASH_OK`, `HEAPBAIT_T5_HIT`, `HEAPBAIT_CN7C_HEAPFIX_RAM`, `HEAPBAIT_CN7C_HEAPFIX_OK`, `HEAPBAIT_CN7C_HEAPFIX_VERIFY`, `CN7C_EXPLOIT`, `HEAPBAIT_STAGE3`, `HEAPBOOM_HDR_OFF`, `HEAPBAIT_NO_REREG`, `HEAPBAIT_WRITE_TIMEOUT_SEC`, `SLA_HDR`. 

**`HEAPBAIT_T5=1` PERSISTED di PowerShell session** — kalau restart `run_heapbait.ps1` classic, harus `Remove-Item Env:HEAPBAIT_T5,...`. 
**`HEAPBAIT_FLASH_FORCE`...** kalau `1`, `skip_*` false → force write. Pakai `run_t5_tune.ps1 -ForceFlash` (F auto dari image, 64 MiB → `0x4200000`) atau `-RepairFSize 0x4200000`; **jangan F `0x10000`** untuk flash. `-ForceFlash` juga set `HEAPBAIT_PRE_ERASE=NO` (lewati erase agar pointer `source_file` DA2 tidak kosong). Kalau inline sukses, `HEAPBAIT_INLINE_FLASH_OK=1` membuat CLI download dilewati.

## Power-cycle
USB off → tahan Vol- → on → preloader PID 2000 (bukan `CrashPreloader`/BROM; kalau BROM butuh auth `auth_sv5.auth cn7c_h788`, `CMD:BOOT-TO`...). 

## Update run `run_heapbait.ps1` classic — Hakujoudai landed!
`tooling\run_heapbait.ps1`, patched DA, env `HEAPBAIT_T5/V3/CN7C_EXPLOIT/CN7C_HEAPFIX_RAM/FLASH_FORCE/INLINE_FLASH_OK/T5_HIT` di-clear, `HEAPBAIT_FORCE=1`, `HEAPBAIT_STAGE3=free`, `HEAPBOOM_HDR_OFF=0x58`, `HEAPBAIT_NO_REREG=1`, `download vendor_boot_b`.
```
[Exploit] Device is vulnerable to HeapBait!
[Exploit] Sending Hakujoudai...
[Exploit] Hakujoudai landed (size: 0x5003734 bytes)
[HeapBait] Stage2 filename size: 0x1388
sled_addr=0x4489F190 dpc=0x40090028 stage3=free hdr_off=0x58 payload_len=0x68 payload_hex=...
[HeapBait] S3: read DOWNLOAD-FILE req
[HeapBait] S3: send overflow payload (0x68b)
[HeapBait] S3: overflow sent. Reading DA data-ack...
[HeapBait] S3: DA data-ack received. Sending abort...
[HeapBait] S3: abort sent, waited 500ms for DA cleanup
[HeapBait] GETBAITED resp err: Protocol(InvalidPacketHeader)
[HeapBait] Hijack gagal (no HAKU). Coba HEAPBOOM_HDR_OFF=58,68,78
os error 31
```
- `hakujoudai landed` + `S3`. Tapi `GETBAITED resp err Protocol(InvalidPacketHeader)`, `Hijack gagal (no HAKU)`. `CMD:EXP-PATCH-MEM`/`heap_fix` not reached. `os error 31`.
- `GETBAITED`. `no HAKU`. `Coba HEAPBOOM_HDR_OFF=58,68,78`. `HEAPBAIT_STAGE3=free`. `HEAPBAIT_NO_REREG=1`. `HEAPBAIT_FORCE=1`.
- `dpc=0x40090028`, `CB_SLOT`, `DPC_ADDR=0x40090028`, `SECURE_CMDS=0x40002DA8`.
- `0x4000C884` still not patched; `0x4000C67C`.

## Latest state
Known-good T5 HIT `exit 0` (patched DA). Classic `HeapBait` `Hakujoudai landed`. Hijack `no HAKU`. Run `19:51` dengan F auto `0x4200000` masih timeout; penyebab baru: pointer `source_file` DA2 kosong setelah erase (`Invalid parameters, src xml file name is null`), lalu fault `0x4000C67C FAR=0x1400...`. Workaround `pre_erase=NO` sudah di kode + `-ForceFlash`; next: ulang Step 2 dengan device preloader. Backup `C:\CN7c\mt6878-cn7c\backups\backup_2026-12-03_14-41-50`.

