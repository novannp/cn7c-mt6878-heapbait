# Re-apply the MT6878 patch to a clean Penumbra clone

> Bahasa Indonesia: [REAPPLY_ID.md](REAPPLY_ID.md)

## Prerequisites

- Rust toolchain + `cargo`
- Clean clone in `..\penumbra\` (`shomykohai/penumbra`, branch `main`)

## Steps

```powershell
cd C:\CN7c\mt6878-cn7c\penumbra
git apply --check ..\patches\penumbra-mt6878.patch
git apply ..\patches\penumbra-mt6878.patch
```

If `git apply` fails because of line endings, try:

```powershell
git apply --ignore-whitespace ..\patches\penumbra-mt6878.patch
```

Files that are not in the patch:

- `run_heapbait.ps1` - the canonical copy is in `..\tooling\`
- `app/src/cli/commands/device/wdt.rs` - extract to the repo root if still needed
- research logs: `docs/HANDOFF_MT6878.md`, `docs/ROADMAP_MT6878.md`, `docs/GHIDRA_FINDINGS.md`

## Build

```powershell
cargo build -p antumbra --no-default-features
```

## Exploit environment (device testing)

- `HEAPBAIT_FORCE=1` - force the exploit on a DA that `is_vulnerable` rejects (experimental only)
- `HEAPBAIT_FNAME_SIZE`, `HEAPBAIT_SPRAY`, `HEAPBAIT_DRY`, `HEAPBAIT_NO_REREG`

## Flash (outside the hub)

```powershell
.\target\debug\antumbra.exe -b libusb -v -d "C:\CN7c\firmware\...\DA_BR.bin" download vendor_boot_b "C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img"
```

## Disclaimer

The patch and settings here were tested only on CN7c / MT6878. Other devices
must be explored independently; offsets, DA behavior, and heap layout can
differ. Do not flash another device without verification.
