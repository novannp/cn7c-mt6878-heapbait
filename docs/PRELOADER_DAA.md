# Preloader `send_da` & DAA / 0x7024 (CN7c, MT6878)

Binary: `firmware/SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1/preloader_cn7c_h788.bin`  
Mapping: GFH load **`0x100000`**, kode mulai file **`0x100`**.

Skrip ringkas: `re/scripts/preloader_send_da_flow.py`

---

## Alur `send_da` (cmd USB **0xD7**, entry **`0x106E6C`**)

```
Baca addr, length (w22), sig_len (w25)
  → download ke 0x40200000 + XOR checksum
  → parse header DA (0x1750D4)

① 0x106F50  bl 0x190AB8   ;; policy / "DAA gate"
       │
       ├─ return 0  ──► 0x107018  (w25=0, return OK ke host)  ★ bypass verify?
       │
       └─ return ≠0 ──► 0x106F60  bl 0x17CC50  (SLA gate)
              │
              ├─ SLA fail ──► w25 = 0x7024  (0x106F68)
              └─ SLA pass ──► 0x10702C

② 0x107054  bl 0x17CC3C   ;; signature (w3 = sig_len)
       │
       ├─ sig_len != 0x100 → return -1 → w25 = 0x7024  (0x10705C)
       └─ RSA verify @ 0x18B850 → fail → w25 = 0x7024

③ 0x107084  return w25 ke PC (0 = sukses)
```

**Koreksi dari log lama:** `0x7024` dipakai untuk **gagal SLA** *dan* **gagal verify signature**.  
Custom DA kamu (`GODLY_DA`, pre-patch) → **`0x7024` dari verify**, bukan dari SLA (SLA device kamu `false`).

---

## `da_policy_chk` @ `0x190AB8`

Membaca **`target_config`** dari **`0x1F80998`**:

| `target_config` | Perilaku |
|-----------------|----------|
| `0` | **`return 0`** → lompat **`0x107018`** (status OK, **tanpa** verify sig di jalur ini) |
| `0x11` (SBC+DAA) | **`return 1`** → lanjut SLA + verify |
| `0x22` (SBC+SLA+DAA) | `bl 0x195FE0` → bit fuse/seccfg (`0x199298(0x1f)` bit 1) → return 0/1 |
| lain | log + **`return 0`** |

**Device kamu (laporan):** SBC+DAA, SLA off → kemungkinan besar **`0x11`** → **`return 1`** → **wajib** lewat **`0x17CC3C`** (RSA-2048, `sig_len == 0x100`).

**Unlock BL** tidak terlihat mengubah branch ini di `send_da` (global `target_config`, bukan string `unlocked`).

---

## `da_sig_verify` @ `0x17CC3C`

```asm
cmp w3, #0x100
b.ne  → return -1     ; sig_len bukan 256 → gagal (bukan crash)
b     → 0x18B850     ; RSA verify blob di akhir DA
```

Tidak ada branch “unlock skip RSA” di sini (static).

---

## BROM vs preloader

| Mode | Port | Catatan |
|------|------|--------|
| BROM | `0003` | Laporan: auth file → **`0x7017`** (jalur lain) |
| Preloader | `2000` | `send_da` di atas; stock **`DA_BR.bin`** lolos; DA lain **`0x7024`** |

---

## Hipotesis bypass (ranked, self-service)

### A. Paksa `target_config == 0` di RAM preloader

Kalau bisa tulis **`0x1F80998`** = 0 (mis. lewat cmd **`0xFD` read32 / `0x80` write32** di dispatcher `0x106B50`), policy chk return 0 → **`0x107018`** (perlu konfirmasi: apakah benar-benar skip download/verify lengkap).

**Belum dites device.** Perlu trace `write32 @ 0x107118` dan apa yang boleh ditulis.

### B. Signature valid untuk CN7c

Patch/ re-sign DA dengan **kunci Transsion** (tidak publik). Inilah yang stock `DA_BR.bin` punya.

### C. `sig_len` ≠ 256

Hanya return **-1** / error, bukan bypass (sudah di RE).

### D. Heap / DA2

Tidak membantu **0x7024** di **preloader** — gate ada sebelum DA2 jalan.

---

## Step device (tanpa servis) — urutan

### 1. Pastikan mode preloader

- Power off total → Vol− → colok USB → **COM preloader (usbser)** — penumbra **`-b serial`** (lihat `LAPORAN_FLASH_CN7c.md`).

### 2. Baseline: stock DA

```powershell
cd C:\CN7c\mt6878-cn7c\penumbra
.\target\debug\antumbra.exe -b serial pgpt -d "C:\CN7c\firmware\...\DA_BR.bin"
```

Harus handshake + DA2 + **partition table** (bukan 7024). **Jangan** ada env `CN7C_EXPLOIT=sla` / `HEAPBAIT_FORCE` di shell — baseline script sudah clear env.

**Hasil prepatch yang kamu dapat (2026):** `SEC: DAA signature verification failed (0x7024)` saat upload DA1 — sesuai RE (RSA gate, bukan SLA).

### 3. Repro 7024 (pre-patch)

```powershell
.\target\debug\antumbra.exe -b serial pgpt -d "C:\CN7c\mt6878-cn7c\da\candidates\DA_BR_PREPATCH_20240704.bin"
```

Harus **`0x7024`** → konfirmasi gate verify, bukan heap.

### 4. Baca `target_config` (eksperimen)

**Tanpa DA** (preloader mode, **jangan** `-d`):

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
.\run_pl_target_config.ps1 show    # GET_TARGET_CONFIG 0xD8 — yang bisa di device DAA
```

`pl-read32 0x1F80998` sering **Timeout** bila **MemReadAuth** aktif (DAA + SBC): preloader tidak menjawab READ32 arbitrer lewat USB.

Atau langsung:

```powershell
.\target\debug\antumbra.exe -b serial pl-read32 0x1F80998 -v
```

Alamat **`0x1F80998`** = sel RAM untuk `da_policy_chk` (bukan bit SBC/SLA/DAA di banner handshake). Expect **`0x11`** (SBC+DAA) atau mirip.

### 5. Eksperimen policy (hati-hati)

Hanya jika step 4 berhasil **dan** RE P1 (`0x107018`) tidak mematikan hipotesis:

```powershell
.\run_pl_target_config.ps1 write0    # konfirmasi YES
# power-cycle → Vol− → USB
.\run_pl_target_config.ps1 verify
.\run_pl_target_config.ps1 prepatch  # expect bukan 7024 jika policy bypass jalan
```

- Backup nilai asli dari log `logs/pl_read_target_config.txt`.
- **Risiko:** brick download path — siap cabut USB / power cycle.

### 6. BROM `0x7017`

`0x7017` = **auth file wajib** (`ToolAuthIsNull`). Preloader tetap DAA/7024 untuk unsigned DA.

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
.\run_brom_baseline.ps1
```

BROM: **Vol+** / `crash`, `-b serial -a <file.auth> -d DA_BR.bin` (`run_brom_baseline.ps1`).

---

## P1 hasil (static, Capstone — `preloader_cn7c_h788.bin`)

**`send_da` sudah download blob ke `0x40200000` + XOR checksum SEBELUM `da_policy_chk`.**

Kalau `da_policy_chk` → **return 0** (`target_config` RAM = 0):

1. `0x107018` — log, `w25 = 0`
2. `0x107084` — kirim status **0** ke host (`0x107198`)
3. `0x1070BC` — `strb #1, [x20,#0xc8]` (flag internal), **`b 0x106c90`** (loop perintah USB)

**Bukan** “OK palsu” saja: handler selesai sukses **tanpa** `da_sig_verify` @ `0x17CC3C`. Host biasanya lanjut **jump DA**. Prep-patch **bisa** naik kalau RAM policy = 0.

Device kamu: RAM `0x1F80998` expect **`0x11`** → `da_policy_chk` return **1** → wajib RSA → **0x7024** (terbukti baseline).  
**READ32/WRITE32 USB timeout** → **tidak bisa** set RAM dari PC.

---

## RE berikutnya (repo)

| ID | Task |
|----|------|
| ~~P1~~ | ✅ di atas |
| P2 | `READ32` mati di preloader CN7c — cek apakah cmd lain (sys region) |
| P3 | BROM **`0x7017`** = auth wajib — skrip `tooling/run_brom_baseline.ps1` |
| P4 | Ghidra rename (opsional) |

---

## File terkait

- `docs/LAPORAN_FLASH_CN7c.md` — 7024 pada GODLY_DA, 7017 BROM
- `docs/FENRIR_CN7c.md` — boot `bl2_ext` (setelah preloader gate terlewati / boot normal)
- `docs/RE_CN7c_EXPLOIT.md` — heap DA = closed

---

## Verdict singkat

| Pertanyaan | Jawaban |
|------------|---------|
| Unlock cukup bypass DAA di `send_da`? | **Tidak** (static) |
| Kenapa stock DA jalan? | **Signature RSA benar** + len 256 |
| Celah `0x107018`? | **Static: skip RSA + sukses send_da** — tapi **RAM tidak bisa di-tweak** dari USB |
| Langkah device | Preloader + stock DA saja; BROM + auth generic → **7024** (lihat `VERDICT_DEVICE_2026-03-23.md`) |

*Update: RE static 2026-12-01, disasm Capstone pada preloader stock CN7c.*