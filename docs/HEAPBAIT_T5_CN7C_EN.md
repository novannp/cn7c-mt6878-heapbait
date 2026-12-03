# HeapBait T5 on CN7c / MT6878 - English Summary

> Bahasa Indonesia: [HEAPBAIT_T5_CN7C_ID.md](HEAPBAIT_T5_CN7C_ID.md).
> Detailed Indonesian research log: [HEAPBAIT_T5_CN7C.md](HEAPBAIT_T5_CN7C.md).

## Disclaimer

This is a **device-specific recovery record** for the Tecno Camon 50 Pro 5G /
50 Ultra 5G (CN7c, MT6878). It is **not a universal MediaTek flashing tool**.
Other devices, even with MT6878 or a similar Dimensity chip, can have different
firmware, DA, partition layout, auth, and heap behavior. If you use any part of
this work on another device, do your **own research and testing**; do not blindly
reuse the offsets, pads, payloads, or runner settings. Use at your own risk.

## Result

Stock `vendor_boot_b` was restored on a bootlooping **Tecno Camon 50 Pro 5G / 50 Ultra 5G**
(**CN7c**, MediaTek **MT6878 / Dimensity 7300/7400**, hw `0x1375`, sub `0x8A00`). The phone now boots
normally.

- Target partition: `vendor_boot_b` only
- Image: `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`
- SHA-256: `E1B819631996687A9C1C5DDA230D8909FE99D61576FB350C33EB021EFCCBE8D2`
- Success run: `2026-12-03 23:16:36`

## Why this path

The normal Transsion DAA/SLA flow requires a CN7c-specific `auth_sv5.auth` and a
stock `DA_BR.bin`. That auth was not available. The T5 path instead uses a
heap corruption in the XML DA to register the flash command handler without the
normal SLA gate.

This is a **recovery research path**, not a replacement for the official auth
flow. Do not use it as a general flashing method.

## Exploit chain (high level)

1. Boot the phone into preloader and load the stock signed DA.
2. Send the T5 payload: a fake mxml type-5 node placed in the DA heap.
3. `mxmlDelete()` dispatches through the fake node and calls
   `reg_func1` (`0x40002DA8`), which registers `WRITE-PARTITION` and other
   flash commands.
4. A successful HIT is confirmed when `SET-HOST-INFO` returns `END(OK)`.
5. Before the DA tears down its heap, send `WRITE-PARTITION` for
   `vendor_boot_b` and stream the image.

## What made the write succeed

### Big-F

For a 64 MiB image, the automatic F is `0x4200000` (image size + 2 MiB).
A small F causes the post-HIT download thread allocation to fail.

### `pre_erase=NO`

`-ForceFlash` sends `<pre_erase>NO</pre_erase>`. The partition had already been
erased in an earlier run, so skipping erase prevents the XML buffer from being
overwritten before `source_file` is used.

### Exact `0xBFF` pad

The decisive allocator fix was a `<pad>` of exactly **`0xBFF`** bytes before
`<source_file>`. This matches the `0xC00` XML escape buffer at `0x40035800`.

- `0x4000` is too large: the allocator skips the bad `0xC00` chunk, and
  `source_file`/checksum lands in it.
- `384` is too small.
- `0xBFF` places the name chunk just after the escape buffer, so the download
  name and checksum use a valid chunk.

### Static `-verified` name

`process_file_sys_op` answers `EXISTS` for paths containing `-verified`. The DA
then uses the static name `vendor_boot_b-verified.bin` (buffer `0x40096120`),
not a heap pointer that can be freed. The `.sig` probe still answers
`NOT-EXISTS`.

### Post-write ACK timeout

The DA completes the storage write and then crashes during heap teardown:

```text
Download_data end.
[Storage Write] storage total size: 67842 KB | write time: 801 ms
data fault: PC at 0x4000c888, FAR 0x1400000014000010
```

`0x4000C888` is `free()` merge-prev reading the leftover `0x1400...` T5 sled.
The write already happened. The DA dies before sending the final ACK, so the
host sees `Timeout`. The runner now treats this as **FLASH OK** when the log
contains `inline flash 100%` plus `Download_data end` / `[Storage Write]`.

## Important addresses

| Symbol | Address / note |
|--------|----------------|
| DA2 base | `0x40000000`, size `0x719F8` |
| `reg_func1` | `0x40002DA8` |
| Type-5 dispatch | `0x40013854` (`ldr x0,[x19,#0x30]; ldr x8,[x19,#0x38]; blr x8`) |
| `mxmlDelete` | `0x400136F8` |
| `read_host_file` | `0x40035C1C` |
| XML escape buffer | `0x40035800` (`0xC00`) |
| `initial_chksum_info` | `0x400026A8` (`malloc(0xA0)`) |
| `WRITE-PARTITION` handler | `0x4000367C` |
| First `file_sys_op` | `0x400368E8` |
| `malloc` | `0x4000C50C` |
| Old checksum crash | `0x4000C67C` |
| Free merge-prev fault | `0x4000C888` |
| `dpc->cb` | `0x40090038` |

## Reproduction

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
$env:HEAPBAIT_WRITE_IDLE_SEC    = '45'
$env:HEAPBAIT_WRITE_TIMEOUT_SEC = '900'
$env:HEAPBAIT_WRITE_PAD_LEN     = '0xBFF'
.\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop -ForceFlash
```

Expected: `SET-HOST-INFO OK`, inline flash to 100%, `Download_data end`, and a
`[Storage Write]` line. A teardown fault after that is expected and does not
mean the write failed.

## Safety limits

- Target only `vendor_boot_b`.
- Do not flash `preloader` or `lk`.
- Do not erase `nvram`, `nvdata`, `nvcfg`, `protect1`, `protect2`, or `proinfo`.
- Do not run the normal auth/SP Flash path as a workaround.
- The phone must be in preloader mode (PID 2000) for this path.

## Credits

See [../CREDITS.md](../CREDITS.md). The upstream Penumbra/Antumbra source is by
Shomy (`shomykohai`) and is licensed AGPL-3.0-or-later. HeapB8 background and
MediaTek tooling credits are listed there.
