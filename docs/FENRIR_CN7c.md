# Fenrir / sprig — verdict preloader CN7c (MT6878)

Binary: `firmware/.../preloader_cn7c_h788.bin` (16.3.0.160SP03, GFH load `0x100000`, code @ file `0x100`).

Script scan: `re/scripts/preloader_fenrir_scan.py` (ADRP scan kasar).

## Ringkasan (jawaban “layak dicoba?”)

| Pertanyaan | Verdict |
|------------|---------|
| Preloader punya rantai `bl2_ext`? | **Ya** — string `bl2_ext`, `load BL2 extension`, log path ~`0x160FB8` (page `0x1AB000+0x778`). |
| Ada log gaya fenrir (`img_auth_required = %x`)? | **Ya** — string @ file `0xA1DB6` (format `[PART]`-style di stack MTK). |
| Ada `seccfg` / `unlocked` / `lock_state`? | **Ya** — `seccfg`, `[SEC_POLICY] lock_state(default)`, literal `unlocked\n`. |
| **Unlock BL → pasti skip verify `bl2_ext`?** | **Belum terbukti** — butuh log runtime (`expdb` / UART) `img_auth_required = 0` saat load, atau trace lebih dalam `0x16Cxxx` / policy table. |
| **Fenrir bisa dipakai hari ini tanpa auth?** | **Tidak** — butuh **flash/inject `lk`** (sprig); kamu **bootloop** + **DAA 0x7024** di `send_da` untuk DA tak sah. |

**Kesimpulan:** secara **static RE**, firmware CN7c **mirip** platform yang dibahas fenrir (ada `bl2_ext` + `img_auth_required`). Itu **cukup** untuk lanjut **RE + satu tes observasi** saat device bisa boot/logging. **Bukan** pengganti auth untuk flash `vendor_boot_b` sekarang.

---

## Bukti ringkas (RE)

### `send_da` (BROM/preloader USB) — tetap keras untuk DAA

| VA | Peran |
|----|--------|
| `0x106E6C` | `send_da`: baca addr/length/**sig_len**, download ke `0x40200000`, checksum |
| `0x106F50` | `bl 0x190AB8` — **DAA / target_config** |
| `0x106F60` | `bl 0x17CC50` — **SLA**; gagal → **`w25 = 0x7024`** |
| `0x10703C` | `bl 0x17CC3C` — signature **harus 256 byte** (`sig_len != 0x100` → error, bukan crash) |

DAA (`0x190AB8`): baca `target_config` @ `0x1F80998`; bandingkan `0x22` / `0x11` / `0`; untuk `0x22` panggil `0x195FE0` (baca bit keamanan lewat `0x199298`).

**Bootloader unlock** tidak mematikan blok ini di jalur `send_da` — cocok dengan pengalaman **DAA 0x7024** + DA pre-patch ditolak.

### Jalur `bl2_ext` (fenrir-relevant)

- Tabel nama partisi / lookup @ `0x1724FC` (walk tabel `0x1F0620`, stride `0x18`) — dipakai juga dari `0x17CD84` (`adr` `bl2_ext`-class flow).
- Log boot ~`0x160F00+`: urutan init, lalu string cluster `METAMETA` / **load BL2 extension** / align.

Ini **bukan** bukti skip-verify; hanya bukti **image `bl2_ext` adalah first-class** di boot flow LK.

### String fenrir-check (R0rt1z2)

Cari saat boot (normal atau minimal UART):

```
img_auth_required = %x
[SEC_POLICY] lock_state(default) = 0x%x
```

Kalau saat unlock kamu lihat **`img_auth_required = 0`** untuk load `bl2_ext` → fenrir **sangat mungkin** apply; kalau selalu `1`/`2` → sprig **tidak** membantu tanpa exploit tulis lain.

---

## Urutan kerja yang masuk akal

1. **RE sudah** (dokumen ini) — tidak ulang heap DA2.
2. **Observasi (perlu device menjawab):** boot sesingkat mungkin → tangkap log preloader/LK (USB log channel / UART jika ada) untuk baris `img_auth_required`.
3. **Kalau langkah 2 positif:** backup `lk` stock → pelajari sprig inject (risiko brick) — **bukan** sebelum punya backup + cara restore.
4. **Flash `vendor_boot_b` tetap:** auth teknisi / servis sampai (2)–(3) berhasil.

---

## Yang tidak dilakukan di sesi ini

- Decompile penuh policy `bl2_ext` vs `lock_state` (butuh Ghidra proj preloader atau trace dinamis).
- Klaim “CN7c pasti fenrir” — MT6878 Transsion **belum** diverifikasi runtime di device ini.

---

## Referensi di repo

- `docs/SESSION_HANDOFF.md` — fenrir/sprig, `send_da` flow
- `docs/RE_CN7c_EXPLOIT.md` — heap DA stock = closed; non-heap = fenrir
- Preloader copy/stock: `firmware/SPFlash_.../preloader_cn7c_h788.bin`