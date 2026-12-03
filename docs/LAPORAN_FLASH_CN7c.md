# Flash Report — Tecno Camon 50 Pro 5G / 50 Ultra 5G (CN7c / MT6878)

## Summary
Device bootloops because `vendor_boot_b` was overwritten with a custom recovery image (oversized ramdisk). Goal: flash the stock `vendor_boot_b`. Main blocker: **DAA (Transsion auth)** + HeapBait exploit timing out.

## Device Info
- Model: Tecno Camon 50 Pro 5G / 50 Ultra 5G (CN7c)
- Chipset: MT6878 / Dimensity 7300/7400 (HW code `0x1375`, subcode `0x8A00`, version `0xCA00`)
- Bootloader: UNLOCKED
- SecCFG: SBC=true, SLA=false, **DAA=true**
- Firmware: `CN7c-16.3.0.160SP03_OP005PF001M1` (Android 16), active slot = b
- Stock DA: `DA_BR.bin` (1,289,292 bytes, version 2026-07-14)

## Attempts

| # | Tool | Result |
|---|---|---|
| 1 | penumbra v1.1.0 (fork, from source) | Preloader handshake failed (replies `0xA0` echo instead of complement). BROM: DA1 rejected `0x7017` (auth file needed). |
| 2 | mtkclient V2.1.4 | Preloader handshake failed (custom Transsion preloader). |
| 3 | AndroidUtility v200.01 | BROM connect OK, but "Disable Auth" → `not supported chipset id` (MT6878). No partition write option. |
| 4 | **penumbra v2.0.0** (shomykohai, CLI build + libusb backend) | **Preloader handshake WORKS** (commit "Drain port during pl handshake on echo"). DA1+DA2 upload & boot SUCCESS. HeapBait detected. **Exploit times out.** |
| 5 | GODLY_DA.bin (custom MT6878 DA) | DA1 rejected `0x7024` (DAA signature verification failed). |

## penumbra v2.0.0 detail (attempt #4)

### What worked
```
Found MTK port: USB 0E8D:2000 (libusb)     ← preloader mode
Handshake completed!
Chip: MT6878/MT6878V/ZA | SBC:true SLA:false DAA:true
Uploading XML DA1 → 0x02000000 (0xC9088)   ✓
Uploading XML DA2 → 0x40000000 (0x71A08)   ✓
Successfully booted to XML DA2
[Exploit] Device is vulnerable to HeapBait!
[HeapBait] No protection patterns found
[Exploit] Found heap_init  @ 0xC258
[Exploit] Found the_heap   @ 0x40090138
[Exploit] Found reg_cmd    @ 0x4000BB04
[Exploit] Found cmd_loop   @ 0x4000BCA4
[Exploit] Found cmd_dpc    @ 0x40090028
```

> Alamat live 142SP10 untuk build saat ini: `reg_cmd = 0x4000BB30`, `cmd_loop = 0x4000BCA4`; `0x4000BC78` adalah blok assert `handler.c:93` (lihat `re/da2/live/README.md`).

### What failed (consistent)
```
[Exploit] Sending Hakujoudai...
Error: Timeout
```
Last debug log lines before the timeout:
```
Sent XML Command: CMD:SECURITY-SET-ALLINONE-SIGNATURE
  source_file: hakujoudai
Received CMD:DOWNLOAD-FILE command.
  Info: Signature
[TX] chunk (0xC bytes) / (0xB6 bytes)
Sent XML Command: CMD:GET-SYS-PROPERTY
  key: DA.SLA
  target_file: MEM://0x0:0x200000
  → (timeout, DA stops responding)
```

**Interpretation:** the `hakujoudai` shellcode (29 KB) fails to upload fully — the DA stops responding during the upload stage (`download_data`). Consistent across many attempts, not a fluke.

## Key Technical Findings
1. **BROM mode** (`0003`): DA upload requires an auth file → `0x7017`.
2. **Preloader mode** (`2000`): handshake only works on penumbra v2.0.0 (v1.1.0 and mtkclient fail, device replies `0xA0` echo).
3. **DA must be signed for this specific device**: custom DAs from other devices fail `0x7024`. Only the stock `DA_BR.bin` from this device's firmware passes DAA.
4. **Serial backend bug**: the `serialport` crate reports the VCOM preloader port as type `Unknown` (not UsbPort), so serial backend detection fails. Workaround: libusb-win32 driver + `-b libusb`.
5. **Handshake is flaky**: only succeeds on a fresh plug (unplug → full power off → plug). Battery must be inserted (without battery the device cycles `0003`/`2000`/`201D`).

## Final Blocker
The **HeapBait** exploit (DAA/SBC bypass) times out while uploading the `hakujoudai` shellcode via `download_data`, against `DA_BR.bin` version 2026-07-14.

## Next Steps / Suggestion
- Track `shomykohai/penumbra` for a HeapBait fix on MT6878 (related issues: #55, #108, #117).
- Per maintainers: these chipsets are already supported for normal operations, but exploits "are gonna take some time".
- Alternatively use a paid service (TFMTool/UnlockTool/Hydra) once the Transsion auth server is online.

---
*Report generated 2026-11-28. Full logs available at `C:\CN7c\penumbra-new\antumbra.log`.*