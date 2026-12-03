# Verdict device + jalur (CN7c, 2026-03-23)

## Yang sudah terbukti di HP

| Uji | Hasil |
|-----|--------|
| Preloader `0xD8` | `0x05` SBC+DAA, MemRead/WriteAuth **off** |
| READ32 USB | **Timeout** (WDT + `0x1F80998`) |
| Stock `DA_BR` + `pgpt` | DA2 OK, **GPT kosong** |
| Prepatch DA | **0x7024** @ DA1 |
| BROM (crash→COM14) | Auth **terkirim**, `0xD8` = **`0xE5`**, MemRead/WriteAuth **on** |
| BROM + `tecno.auth` + stock DA | Tetap **0x7024** (bukan auth CN7c) |
| BROM setelah `send_auth` | `target_config` **0xE5** — **MemReadAuth + MemWriteAuth ON** (preloader `0x05` keduanya off) |
| BROM `pl-brom-probe` | READ32 WDT + policy → **`0x1d08`** (bukan timeout): auth generic tidak buka akses mem |

## Jalur mati (jangan ulang)

- HeapBait / sla / `CN7C_EXPLOIT`
- Sweep **v3 hdr** / **T5 @0x50** / **shape dua-AIO** di DA stock (verdict empiris 2026-12-03, lihat `HEAPBAIT_T5_CN7C.md` §11.16)
- `pl-write32` / RAM policy
- `download` / `rf` tanpa GPT
- BROM dengan auth generic yang ada di repo

## Satu-satunya mode device berguna

**Preloader + `DA_BR.bin`** — untuk baseline, bukan flash.

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
.\run_preloader_baseline.ps1   # stock saja, Enter saat prepatch prompt → Ctrl+C ok
```

## Lanjut di PC (tanpa HP)

| # | Task | File |
|---|------|------|
| 1 | Auth GFH: bandingkan jika dapat `.auth` CN7c | `re/scripts/parse_tool_auth.py` |
| 2 | P1 `0x107018` (skip RSA jika RAM=0) — **tak bisa dipakai device** | `docs/PRELOADER_DAA.md` |
| 3 | DA2 `reg_func1` / lazy SLA — butuh exploit baru atau auth asli | `docs/RE_CN7c_EXPLOIT.md` |

## Tujuan flash

`vendor_boot_b` → `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`  
**Baru mungkin** setelah GPT kebuka atau auth Transsion project **cn7c_h788** valid.