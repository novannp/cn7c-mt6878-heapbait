# CN7c DA heapfix (hanya folder ini)

**Tidak** memakai `antumbra patch-da`, **tidak** mengubah `penumbra/.../patch.rs`,
**tidak** memakai `DA_patched.bin` / `SPFlash_FIX_vendor_boot_b` DA.

Jalur **utama (2025-12):** patch **4 byte di RAM** (`HEAPBAIT_CN7C_HEAPFIX_RAM=1` di runner T5)
lewat DA extensions + `ExtWriteMem` — **DA stock signed**, tanpa DAA `0x7024`.

File **`DA_BR_heapfix.bin`** tetap ada untuk verifikasi RE (`build_heapfix.ps1`), **jangan**
dipakai upload di preloader CN7c.

## Masalah

Setelah T5 HIT, `free(buf)` → `FUN_4000c7cc` merge-prev:

- `PC=0x4000C888` = `ldr x11, [x10, #0x10]` (baca `prev->size`)
- `FAR≈0x1400000014000010` — prev bukan chunk heap valid

Decomp: `re/da2/da2/ghidra/decomp_0x4000C7CC.c` **L37–L47**.

## Patch (satu instruksi)

| VA | Sebelum | Sesudah |
|----|---------|---------|
| `0x4000C884` | `cbz x10, #0x4000c8b8` | `b #0x4000c8b8` |

Lewati seluruh blok merge-prev; lanjut ke merge-next @ `0x4000C8B8`.

## Alur (seperti OpenCode: cek decomp dulu)

```powershell
cd C:\CN7c\mt6878-cn7c\tooling\da_fix
.\build_heapfix.ps1
python .\verify_heapfix.py   # wajib OK
```

`build_heapfix.ps1` → `DA_BR_heapfix.bin` + hash DA2 di DA1 diperbarui.

## Batas DAA (run 13:31)

**`DA_BR_heapfix.bin` gagal di preloader:** `DAA signature verification failed (0x7024)` saat
upload DA1 — file DA diubah (4 byte DA2 + hash DA1), tanda resmi Tecno tidak cocok lagi.

- **HIT / `SET-HOST-INFO OK`** → pakai **DA stock** + T5 chain-loop (sudah pernah HIT).
- **Heapfix RAM** → `penumbra/core/src/exploit/cn7c_heapfix_ram.rs`, dipanggil setelah
  `NotifyInitHw` jika `HEAPBAIT_CN7C_HEAPFIX_RAM=1` (default `run_heapbait_t5.ps1`).
- **Heapfix sebagai file** → tetap tertahan DAA; hanya untuk diff/verify lokal.

UART `ovf.bin` di kartu hasil **0x7024** bisa **sisa log lama** — run ini tidak sampai DA2.

## Run T5 + inline flash

```powershell
cd C:\CN7c\mt6878-cn7c\tooling\da_fix
.\run_heapbait_t5.ps1          # DA stock + RAM heapfix default
.\run_heapbait_t5.ps1 -NoRamHeapfix   # baseline tanpa patch RAM
# atau chain-loop:
cd ..\..
.\tooling\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop
```

Cari di log host: `[CN7c heapfix RAM] ExtWriteMem OK (0d000014)`.
Jika extensions gagal: `[CN7c heapfix RAM] extensions tidak jalan` — inline flash pasca-HIT masih rapuh.

## File

| File | Fungsi |
|------|--------|
| `verify_heapfix.py` | decomp L37–47 + disasm before/after |
| `apply_heapfix_to_da.py` | tulis patch + hash DA1 |
| `build_heapfix.ps1` | verify lalu apply |
| `DA_BR_heapfix.bin` | keluaran (gitignore boleh) |
| `run_heapbait_t5.ps1` | default DA **stock** + `HEAPBAIT_CN7C_HEAPFIX_RAM=1` |
| `../penumbra/.../cn7c_heapfix_ram.rs` | runtime `ExtWriteMem` @ `0x4000C884` |

## Sumber stock

`C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin`

Live DA2 slice: `re/work/firmware_160SP03/da2_0x1375.bin` (`0x719F8`).