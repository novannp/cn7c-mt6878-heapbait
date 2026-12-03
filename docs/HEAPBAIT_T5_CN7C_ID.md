# HeapBait T5 di CN7c / MT6878 - Ringkasan Indonesia

> English: [HEAPBAIT_T5_CN7C_EN.md](HEAPBAIT_T5_CN7C_EN.md).
> Log riset lengkap: [HEAPBAIT_T5_CN7C.md](HEAPBAIT_T5_CN7C.md).

## Disclaimer

Ini adalah catatan pemulihan **khusus** Tecno Camon 50 Pro 5G / 50 Ultra 5G
(CN7c, MT6878). Ini bukan tool flashing MediaTek universal. Perangkat lain,
meskipun memakai MT6878 atau chip Dimensity yang mirip, bisa punya firmware,
DA, layout partisi, auth, dan perilaku heap yang berbeda. Untuk perangkat lain,
kamu harus melakukan **riset dan pengujian sendiri**; jangan memakai ulang
offset, pad, payload, atau setting runner tanpa verifikasi. Risiko ditanggung
sendiri.

## Hasil

`vendor_boot_b` stock berhasil dipulihkan pada **Tecno Camon 50 Pro 5G / 50
Ultra 5G** (**CN7c**, MediaTek **MT6878 / Dimensity 7300/7400**, hw `0x1375`,
sub `0x8A00`) yang bootloop. HP sekarang boot normal.

- Target partisi: hanya `vendor_boot_b`
- Image: `C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img`
- SHA-256: `E1B819631996687A9C1C5DDA230D8909FE99D61576FB350C33EB021EFCCBE8D2`
- Run sukses: `2026-12-03 23:16:36`

## Kenapa jalur ini

Alur normal Transsion DAA/SLA butuh `auth_sv5.auth` khusus CN7c dan
`DA_BR.bin` stock. Auth itu tidak tersedia. Jalur T5 memakai korupsi heap di
XML DA untuk mendaftarkan handler perintah flash tanpa gerbang SLA normal.

Ini adalah **jalur riset pemulihan**, bukan pengganti alur auth resmi. Jangan
dipakai sebagai metode flashing umum.

## Rantai exploit (garis besar)

1. Boot HP ke preloader dan muat DA stock yang sudah ditandatangani.
2. Kirim payload T5: node mxml type-5 palsu yang diletakkan di heap DA.
3. `mxmlDelete()` melakukan dispatch lewat node palsu dan memanggil
   `reg_func1` (`0x40002DA8`), yang mendaftarkan `WRITE-PARTITION` dan perintah
   flash lain.
4. HIT dianggap berhasil saat `SET-HOST-INFO` mengembalikan `END(OK)`.
5. Sebelum DA membersihkan heap, kirim `WRITE-PARTITION` untuk `vendor_boot_b`
   dan streaming image.

## Yang membuat write berhasil

### Big-F

Untuk image 64 MiB, F otomatis adalah `0x4200000` (ukuran image + 2 MiB). F
yang terlalu kecil membuat alokasi thread download setelah HIT gagal.

### `pre_erase=NO`

`-ForceFlash` mengirim `<pre_erase>NO</pre_erase>`. Partisi sudah dihapus pada
run sebelumnya, jadi melewati erase mencegah buffer XML ditimpa sebelum
`source_file` dipakai.

### Pad `0xBFF` yang tepat

Perbaikan allocator yang menentukan adalah `<pad>` tepat **`0xBFF`** byte
sebelum `<source_file>`. Ini cocok dengan buffer escape XML `0xC00` di
`0x40035800`.

- `0x4000` terlalu besar: allocator melewati chunk `0xC00` yang buruk, dan
  `source_file`/checksum masuk ke sana.
- `384` terlalu kecil.
- `0xBFF` menempatkan chunk nama tepat setelah buffer escape, sehingga nama
  download dan checksum memakai chunk yang valid.

### Nama statis `-verified`

`process_file_sys_op` menjawab `EXISTS` untuk path yang mengandung
`-verified`. DA lalu memakai nama statis `vendor_boot_b-verified.bin` (buffer
`0x40096120`), bukan pointer heap yang bisa di-free. Probe `.sig` tetap
menjawab `NOT-EXISTS`.

### Timeout ACK setelah write

DA menyelesaikan storage write lalu crash saat teardown heap:

```text
Download_data end.
[Storage Write] storage total size: 67842 KB | write time: 801 ms
data fault: PC at 0x4000c888, FAR 0x1400000014000010
```

`0x4000C888` adalah `free()` merge-prev yang membaca sisa T5 sled `0x1400...`.
Write sudah terjadi. DA mati sebelum mengirim ACK final, jadi host melihat
`Timeout`. Runner sekarang menganggap ini **FLASH OK** kalau log berisi
`inline flash 100%` plus `Download_data end` / `[Storage Write]`.

## Alamat penting

| Simbol | Alamat / catatan |
|--------|------------------|
| Base DA2 | `0x40000000`, size `0x719F8` |
| `reg_func1` | `0x40002DA8` |
| Dispatch Type-5 | `0x40013854` (`ldr x0,[x19,#0x30]; ldr x8,[x19,#0x38]; blr x8`) |
| `mxmlDelete` | `0x400136F8` |
| `read_host_file` | `0x40035C1C` |
| Buffer escape XML | `0x40035800` (`0xC00`) |
| `initial_chksum_info` | `0x400026A8` (`malloc(0xA0)`) |
| Handler `WRITE-PARTITION` | `0x4000367C` |
| `file_sys_op` pertama | `0x400368E8` |
| `malloc` | `0x4000C50C` |
| Crash checksum lama | `0x4000C67C` |
| Fault free merge-prev | `0x4000C888` |
| `dpc->cb` | `0x40090038` |

## Reproduksi

```powershell
cd C:\CN7c\mt6878-cn7c\tooling
$env:HEAPBAIT_WRITE_IDLE_SEC    = '45'
$env:HEAPBAIT_WRITE_TIMEOUT_SEC = '900'
$env:HEAPBAIT_WRITE_PAD_LEN     = '0xBFF'
.\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop -ForceFlash
```

Yang diharapkan: `SET-HOST-INFO OK`, inline flash sampai 100%,
`Download_data end`, dan baris `[Storage Write]`. Fault teardown setelah itu
normal dan bukan berarti write gagal.

## Batas keamanan

- Target hanya `vendor_boot_b`.
- Jangan flash `preloader` atau `lk`.
- Jangan hapus `nvram`, `nvdata`, `nvcfg`, `protect1`, `protect2`, atau
  `proinfo`.
- Jangan memakai alur auth/SP Flash normal sebagai jalan pintas.
- HP harus dalam mode preloader (PID 2000) untuk jalur ini.

## Kredit

Lihat [../CREDITS_ID.md](../CREDITS_ID.md). Source upstream Penumbra/Antumbra
dibuat oleh Shomy (`shomykohai`) dengan lisensi AGPL-3.0-or-later. Latar
belakang HeapB8 dan kredit tooling MediaTek ada di sana.
