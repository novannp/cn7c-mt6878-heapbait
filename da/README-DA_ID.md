# Katalog Download Agent (MT6878)

> English: [README-DA.md](README-DA.md)

| Lokasi | Deskripsi |
|--------|-----------|
| `stock/` | Salinan DA stock; lihat DA recovery terverifikasi di bawah |
| `candidates/` | DA dari perangkat/koleksi lain (GODLY, Xiaomi, prepatch, zip, auth) |
| `dumps/` | Potongan DA2/DA1 untuk RE (`da2_tecno*.bin`, dll.) |

### DA recovery terverifikasi

`stock/DA_BR_CN7c_success_2026-03-11.bin` adalah **DA stock persis yang dipakai
saat recovery CN7c berhasil**.

- Versi: `MTK_DA_v6_2026-03-11 11:07:56`
- Size: `1.284.924` bytes (`0x139B3C`)
- SHA-256: `E02F35779091B30A9B400A9819EF3DC1DF9925093B957C6279223C76E7CFF072`
- File checksum: `stock/DA_BR_CN7c_success_2026-03-11.sha256`

`stock/DA_BR_CN7c_stock.bin` adalah build Juli yang lebih baru dan **tidak**
dipakai pada run sukses.

## Status build (ringkasan)

| File (kandidat) | Catatan |
|-----------------|---------|
| `DA_BR_PREPATCH_20240704.bin` | Kandidat **pre-patch** - verifikasi dengan `strings` + hw `0x1375` |
| `DA_BR.bin` / `GODLY_DA.bin` | Biasanya **post-patch** 2025 |
| `DA_BR_xiaomi.bin` | Post-patch (referensi issue mtkclient) |
| `DA_BR.2025-01.bf65233e.bin` | Pre-patch? - sering berupa **zip terenkripsi** |

Verifikasi cepat:

```powershell
xxd -l 32 candidates\DA_BR_....bin
strings candidates\DA_BR_....bin | Select-String MTK_DA_v6
```

String `"Dest XML file name buffer overflow"` berarti DA mengenali overflow
tersebut (HeapB8 klasik sudah mati).

## Disclaimer

Katalog ini khusus untuk riset CN7c / MT6878. DA dari perangkat lain belum
tentu kompatibel; jangan memakai binary atau offset dari daftar ini pada
perangkat lain tanpa riset dan verifikasi sendiri.
