# Katalog Download Agent (MT6878)

> English: [README-DA.md](README-DA.md)

| Lokasi | Deskripsi |
|--------|-----------|
| `stock/` | Salinan/hardlink DA dari paket SP Flash CN7c (`DA_BR_CN7c_stock.bin`) - **post-patch** |
| `candidates/` | DA dari perangkat/koleksi lain (GODLY, Xiaomi, prepatch, zip, auth) |
| `dumps/` | Potongan DA2/DA1 untuk RE (`da2_tecno*.bin`, dll.) |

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
