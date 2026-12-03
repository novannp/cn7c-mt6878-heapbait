# Describe the bug

HeapBait exploit fails on MT6878 (Dimensity 7300/7400). Preloader handshake, DA1/DA2 upload, and HeapBait vulnerability detection all succeed, but the exploit stalls - first at the `hakujoudai` shellcode upload, and (after a timeout fix) at the Stage 3 heap-overflow trigger.

- **Expected:** HeapBait exploit completes (DAA/SBC bypass), then the partition write proceeds normally.
- **Actual:** `Error: Timeout`. Originally right after `[Exploit] Sending Hakujoudai...`; after increasing the `read_ack` timeout, the shellcode upload succeeds but the DA crashes at the overflow trigger.

## Information
* Version of Penumbra (or commit rev): `ba90a8c` (core: Drain port during pl handshake on echo, 2026-10-26)
* Version of Antumbra: `2.0.0`
* OS: Windows 11

## Steps to reproduce the bug & eventual errors
1. Device: Tecno Camon 50 Pro 5G / 50 Ultra 5G (CN7c), MT6878, HW code `0x1375`, SBC=true SLA=false DAA=true, bootloader UNLOCKED, bootlooping (corrupted `vendor_boot_b`).
2. Connect in **preloader mode** (power off + plug USB, no buttons). USB driver: libusb-win32, backend `-b libusb`.
3. Run:
   ```
   antumbra.exe -b libusb download vendor_boot_b vendor_boot_STOCK_16.3.0.160SP03.img -d DA_BR.bin
   ```
   (`DA_BR.bin` from `CN7c-16.3.0.160SP03_OP005PF001M1` firmware, DA version 2026-07-14)

Observed flow:
```
Handshake completed!
Chip: MT6878 | SBC:true SLA:false DAA:true
Uploading XML DA1 → 0x02000000 (0xC9088)   OK
Uploading XML DA2 → 0x40000000 (0x71A08)   OK
Successfully booted to XML DA2
[Exploit] Device is vulnerable to HeapBait!
[Exploit] Sending Hakujoudai...
```

HeapBait analysis (successful) before the stall:
```
[Exploit] Found heap_init @ 0xC258
[Exploit] Found the_heap   @ 0x40090138
[Exploit] Found reg_cmd    @ 0x4000BB04
[Exploit] Found cmd_loop   @ 0x4000BCA4
[Exploit] Found cmd_dpc    @ 0x40090028
```

> Alamat live 142SP10 untuk build saat ini: `reg_cmd = 0x4000BB30`, `cmd_loop = 0x4000BCA4`; `0x4000BC78` adalah blok assert `handler.c:93` (lihat `re/da2/live/README.md`).

## Root cause findings

### 1. Shellcode upload timeout (`read_ack`)
The `read_ack` right after `ack(port, Some(size))` runs with `MIN_TIMEOUT` (1s). The HeapBait NOP sled is ~80 MB (`HEAP_SIZE = 0x32000000`, `NOP.repeat(HEAP_SIZE/40)`), so the DA needs longer to process the size ack.

The `CMD:DOWNLOAD-FILE` response for the AIO1 signature upload:
```xml
<info>Signature</info>
<source_file>hakujoudai</source_file>
<packet_length>0x200000</packet_length>
```

Fix (tested): set `port.set_timeout(timeout)` (MAX_TIMEOUT = 10s) before that `read_ack`. After this, the shellcode upload succeeds:
```
[Exploit] Hakujoudai landed (size: 0x5003734 bytes)
```

### 2. Stage 3 heap-overflow trigger crashes the DA
After sending the `0x1410`-byte overflow payload, the DA replies with a 4-byte packet (not `OK\0`) and then stops responding (timeout). The DA is crashing mid-response.

The overflow writes a fake chunk header (`ptr` = `dpc`, `size` = `addr`). `find_dpc` resolves `cmd_dpc = 0x40090028` via a heuristic (`str_xref("\n@Protocol: DPC CALL\n")` → BL → BL → `reg_value(off + 12)` → `wrapping_sub(8)`).

Values observed:
- `dpc` = `0x40090028`
- `SLED_OFF` = 72 MB → `addr = 0x40000000 + 0x04800000 = 0x44800000`
- shellcode heap base = `0x40090138`

### 3. `dpc` and `addr` are verified correct — issue is in the heap manager
Disassembling the DPC registration function (~`0x7adc`) shows the callback lives at `0x40090030` (first field):
```
0x40007ae0 add  x8, x8, #0x30      ; x8 = 0x40090030 (DPC struct)
0x40007ae8 add  x9, x9, #0xd90      ; x9 = callback function
0x40007afc str  x9, [x8]            ; [0x40090030] = callback
0x40007b04 bl   #0x4000ff48         ; register DPC
```
So `find_dpc` returning `0x40090028` (callback `0x40090030` minus 8) is **correct**, and `addr = 0x44800000` is inside the NOP sled. The overflow does corrupt the heap, but the DA crashes during its normal post-overflow operation instead of redirecting to the shellcode.

### 4. Root cause of the Stage 3 crash: unlink write corrupts the redirect target
The DA's heap-manager unlink (disassembled around `0xc2a4`) is a doubly-linked-list unlink:
```
0x4000c2a4 ldp x12, x13, [x10]   ; x12 = [chunk] (prev), x13 = [chunk+8] (next)
0x4000c2a8 str x12, [x13]        ; [next] = prev   → [0x44800000] = 0x40090028
0x4000c2b0 str x13, [x12, #8]    ; [prev+8] = next → [0x40090030] = 0x44800000 (callback)
```
The fake header is `prev = dpc = 0x40090028`, `next = addr = 0x44800000`. So:
1. The callback (`0x40090030`) is overwritten with `0x44800000` (the NOP-sled address) — intended redirect.
2. But `0x44800000` itself is overwritten with `0x40090028` by the first write.

`0x40090028` is an **unallocated ARM64 instruction** (capstone cannot decode it), so when the DPC calls the callback at `0x44800000`, execution hits an undefined instruction and crashes. In other words, the `next`/`size` value (`addr`) is simultaneously the redirect target and the location corrupted by the first unlink write. On this DA the heap/`SLED_OFF` layout makes that self-corruption land exactly on the entry point.

## Attachments
- `antumbra.log` (full debug log)
- `DA_BR.bin` (stock DA for CN7c, version 2026-07-14)

[issue_attachments.zip](https://github.com/user-attachments/files/35528913/issue_attachments.zip)