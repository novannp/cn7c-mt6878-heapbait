# Recovery stock CN7c (MT6878) — resep yang terbukti boot

> Hasil sesi 2026-12-11. Device sempat brick karena `vendor_boot` layout salah
> (overlay129/131) dan `vbmeta` tanpa signature (`vbmeta_disable.img` 256 B).
> Resep di bawah ini yang akhirnya membuat device boot normal.

## Kondisi awal yang dipulihkan

| Partisi | Sumber | Catatan |
|---|---|---|
| `super` | `D:\CN7c_backup\1694225634000281\system2026-12-08--18-23-03\super.emmc.win` | 15.5 GB, sparse-able, layout stock |
| `boot_a` | `...\2026-12-08--18-27-46_BP2A250605031A3_release-keys\boot.emmc.win` | |
| `vendor_boot_a` | `...\2026-12-08--18-27-46_...\vendor_boot.emmc.win` | stock (atau OrangeFox overlay127) |
| `init_boot_a` | `...\2026-12-08--18-27-46_...\init_boot.emmc.win` | |
| `dtbo_a` | `...\2026-12-08--18-27-46_...\dtbo.emmc.win` | |
| `vbmeta_a` | `...\vbmeta.emmc.win` | **dengan flag disable** |
| `vbmeta_system_a` | `...\vbmeta_system.emmc.win` | **dengan flag disable** |
| `vbmeta_vendor_a` | `...\vbmeta_vendor.emmc.win` | **dengan flag disable** |

## Langkah (fastboot / bootloader, bukan fastbootd)

```powershell
$BK = "D:\CN7c_backup\1694225634000281\2026-12-08--18-27-46_BP2A250605031A3_release-keys"
$SP = "D:\CN7c_backup\1694225634000281\system2026-12-08--18-23-03\super.emmc.win"

fastboot getvar current-slot            # harus a
fastboot flash super $SP
fastboot flash boot_a        "$BK\boot.emmc.win"
fastboot flash vendor_boot_a "$BK\vendor_boot.emmc.win"
fastboot flash init_boot_a   "$BK\init_boot.emmc.win"
fastboot flash dtbo_a        "$BK\dtbo.emmc.win"

fastboot --disable-verity --disable-verification flash vbmeta_a        "$BK\vbmeta.emmc.win"
fastboot --disable-verity --disable-verification flash vbmeta_system_a "$BK\vbmeta_system.emmc.win"
fastboot --disable-verity --disable-verification flash vbmeta_vendor_a "$BK\vbmeta_vendor.emmc.win"

fastboot reboot
```

Boot normal ±1–2 menit.

## Hal yang TIDAK boleh diulang

- **`vbmeta_disable.img` 256 byte tanpa signature** → bootloader menolak boot
  sepenuhnya (brick senyap). Selalu pakai vbmeta dari backup + flag disable.
- **Edit fstab `vendor_boot` lalu repack dengan ukuran ramdisk berbeda** →
  DTB di vendor_boot CN7c berada di offset tetap (`0x3B87040`); kalau ukuran
  ramdisk berubah, DTB bergeser dan bootloader gagal. Inilah penyebab brick
  overlay129/131.
- **`WRITE-PARTITION` di DA stock untuk partisi 64 MB** → DA melaporkan
  `src xml file name is null`; hanya ukuran yang pas partisi (mis. vbmeta 8 MB)
  yang berhasil.

## Jalur pemulihan alternatif (jika fastboot mati)

T5 HeapBait (HP di preloader PID 2000):

```powershell
powershell -ExecutionPolicy Bypass -File tooling\da_fix\vbmeta_restore.ps1 -Part vbmeta_a
```

T5 HIT → inline flash partisi 8 MB berhasil. Untuk `vendor_boot` 64 MB jalur ini
tidak andal.

## Backup yang masih kurang

`metadata` (71 MB) **tidak ikut ter-backup** pada 8 Des. Tanpa itu, OrangeFox
tidak bisa decrypt `/data` dan init bisa berhenti. Buat sekarang:

```sh
# Terminal OrangeFox (root)
dd if=/dev/block/by-name/metadata of=/sdcard/Fox/metadata_backup.img bs=1M
# hasil harus 71.057.408 byte (0x46F8000)
```

## Catatan GSI

GSI (LineageOS/EvoX) butuh dua hal sekaligus:
1. vbmeta dengan `--disable-verity --disable-verification`, **dan**
2. fstab first-stage tanpa `avb`/`avb_keys` untuk system/system_ext/product
   (tidak bisa dilakukan aman di vendor_boot CN7c karena DTB hardcoded).

Selama fstab masih ber-`avb`, GSI akan reboot sendiri atau berhenti di logo.
