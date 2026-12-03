# Re-apply patch MT6878 ke clone Penumbra bersih

> English: [REAPPLY.md](REAPPLY.md)

## Prasyarat

- Toolchain Rust + `cargo`
- Clone bersih di `..\penumbra\` (`shomykohai/penumbra`, branch `main`)

## Langkah

```powershell
cd C:\CN7c\mt6878-cn7c\penumbra
git apply --check ..\patches\penumbra-mt6878.patch
git apply ..\patches\penumbra-mt6878.patch
```

Kalau `git apply` gagal karena line ending, coba:

```powershell
git apply --ignore-whitespace ..\patches\penumbra-mt6878.patch
```

File yang tidak ada di patch:

- `run_heapbait.ps1` - salinan kanonis ada di `..\tooling\`
- `app/src/cli/commands/device/wdt.rs` - ekstrak ke root repo kalau masih perlu
- log riset: `docs/HANDOFF_MT6878.md`, `docs/ROADMAP_MT6878.md`,
  `docs/GHIDRA_FINDINGS.md`

## Build

```powershell
cargo build -p antumbra --no-default-features
```

## Environment exploit (uji perangkat)

- `HEAPBAIT_FORCE=1` - paksa exploit pada DA yang ditolak `is_vulnerable`
  (eksperimental)
- `HEAPBAIT_FNAME_SIZE`, `HEAPBAIT_SPRAY`, `HEAPBAIT_DRY`,
  `HEAPBAIT_NO_REREG`

## Flash (di luar hub)

```powershell
.\target\debug\antumbra.exe -b libusb -v -d "C:\CN7c\firmware\...\DA_BR.bin" download vendor_boot_b "C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img"
```

## Disclaimer

Patch dan setting di sini hanya untuk CN7c / MT6878 yang sudah diuji. Perangkat
lain harus dieksplorasi sendiri; offset, DA, dan perilaku heap bisa berbeda.
Jangan flash perangkat lain tanpa verifikasi.
