# DA2 live 142SP10 (CN7c firmware 2026-03-11)

Sumber: `C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin`

- SHA-256: `E02F35779091B30A9B400A9819EF3DC1DF9925093B957C6279223C76E7CFF072`
- DA2 base di file: `0xC8044`
- DA2 length: `0x719F8`
- File kerja: `da2_live_142SP10.bin`
- VA = `0x40000000 + offset`

## Peta alamat live yang sudah diverifikasi

| Simbol | Alamat | Bukti |
|--------|-------:|-------|
| `reg_func1` | `0x40002DA8` | dipanggil `0x40008A30` |
| `reg_func2` | `0x4000301C` | dipanggil `0x40002694` |
| `main` | `0x40002634` | memanggil `reg_func2` lalu `cmd_loop` |
| `cmd_loop` | **`0x4000BCA4`** | dipanggil `0x40002698` |
| `ALLINONE-SIGNATURE` handler | `0x40008654` | command T5 |
| `read_host_file` | `0x40035C1C` | dipanggil handler `0x400086F8`/`0x40008708` |
| `free(buf)` | `0x4000C4A0` -> `0x4000C7E0` | error path `0x400087BC` |
| `mxmlDelete` | `0x400136F8` | error path `0x4000875C` |
| type-5 `blr` | `0x40013854` | `ldr x0,[x19,#0x30]; ldr x8,[x19,#0x38]; blr x8` |
| register command | `0x4000BB30` | malloc `0x28`, prepend list |
| register var | `0x4000BBF4` | blok assert line 93 di `0x4000BC78` |

## Jebakan

`0x4000BC78` adalah alamat **stock 2026-07-14**, bukan command loop live. Di build live, `0x4000BC78` adalah blok assert `handler.c:93 NULL != var`; callback ke sana langsung memicu assert, bukan memulai loop.

`reg_func1` bukan bagian dari handler `SECURITY-SET-ALLINONE-SIGNATURE` (`0x40008654`). Jalur normal ke `reg_func1` ada di handler `SECURITY-SET-FLASH-POLICY` (`0x4000895C`) setelah verifikasi SLA. T5 memanggil `reg_func1` langsung lewat fake type-5 callback saat `mxmlDelete` pada error path all-in-one.
