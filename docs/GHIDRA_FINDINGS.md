# GHIDRA FINDINGS — DA2 MT6878 (ARM64, base 0x40000000)

> Hasil decompile Ghidra 12.1.4 headless. Binary: `re/da2/da2_code.bin` (region DA2
> offset 0xc9144 len 0x71b08, sig 0x100 DI AKHIR region, code len 0x71a08).
> Penting: code = `data[0xc9144 .. 0xc9144+0x71a08]`, bukan `0xc9244` (sig di belakang).

## Setup Ghidra (biar mantap, bukan REA MCP yang nolak ARM64 di Windows)
```
analyzeHeadless.bat <proj> DA2 -import da2_code.bin \
  -processor AARCH64:LE:64:v8A -loader BinaryLoader -loader-baseAddr 0x40000000 \
  -scriptPath . -postScript DecompileDump.java -overwrite
```
- REA MCP Windows cuma support PE x86/x64 + raw 6502 → ARM64 raw ditolak.
- Ghidra langsung (headless) jalan normal. Decompiler ARM64 OK.

## Map fungsi (hasil decompile)
| Alamat | Nama / peran |
|---|---|
| `0x4000bc78` | command dispatcher (loop terima CMD, parse XML, lookup tabel, panggil handler) |
| `0x40002da8` | `dagent_register_commands` bagian flash (register CMD → handler) |
| `0x4000301c` | register CMD security (NOTIFY-INIT-HW, SECURITY-*, GET-SYS-PROPERTY, DA.SLA) |
| `0x4000bb04` | `register_cmd(name, policy_flag, handler)` → linked-list node 0x28 byte |
| `0x40011d38` | **mxmlLoadString** (parser XML full, 828 baris decompile) |
| `0x40013cf0` | mxml find-node by path (`da/command`, `da/version`, dst) |
| `0x40013694` | mxml get node value/text |
| `0x400136cc` | mxml delete tree |
| `0x40013ba4` | mxml tree walk (find by name/attr) |
| `0x40013540` | UTF-8 encoder + grow buffer (append char) |
| `0x40013018` | mxml getc (decode UTF-8/16/32 → codepoint) |
| `0x400132ec` | mxml entity decode (`&amp;` `&#xNN;`) — buffer 64 byte, ada bound |
| `0x400357d4` | XML-escape filename (`"` `&` `<` `>` → entity). **Fix HeapBait**: bound 0xbf9 → "Dest XML file name buffer overflow" |
| `0x40035bf0` | `fp_read_host_file` (baca file dari host, chunk) |
| `0x40009b84` | **SLA verify** (EMSG signature → set `_DAT_40090110=1` jika match) |
| `0x4000895c` | handler `SECURITY-SET-FLASH-POLICY` → "Server is not authenticated. Locked." |
| `0x40007d54` | handler `WRITE-PRIVATE-CERT` (`cmd_set_cert_file`) |
| `0x4000367c` | handler `WRITE-PARTITION` (ada "Security deny for [%s]") |
| `0x40038368` / `0x400383b8` | security policy check (dipanggil WRITE-PARTITION, TIDAK dipanggil cert) |
| `0x40016ee8` | cari partisi di tabel GPT by name |
| `0x4001023c` | tulis cert ke partisi (via fn-pointer `PTR_FUN_4006c290`) |

## Struktur tabel command (linked list, node 0x28)
```
[0] next, [1] policy_flag, [2] name_ptr, [3] 0, [4] handler
```
- Lookup di dispatcher: `strncmp(node[2], cmd_xml, 0x40)==0` → panggil `node[4]`.
- FLASH-ALL & FLASH-UPDATE di-register 2x (policy flag `0x40065c2d` vs `0x4005d51a`).

## Alur SLA
1. Host kirim `SECURITY-SET-ALLINONE-SIGNATURE` (EMSG) → `FUN_40009b84`.
2. Verify signature → banding DA hash vs server hash (`FUN_4000f974`=memcmp).
3. Match → `_DAT_40090110 = 1` (auth flag), return 0.
4. Flash cmd (mis. WRITE-PARTITION) cek policy via `FUN_40038368/383b8` → kalau deny: "Security deny for [%s]".

## Temuan penting: WRITE-PRIVATE-CERT TANPA policy check
Handler `0x40007d54`:
1. Parse XML → ambil `da/arg/source_file` (nama file host).
2. `fp_read_host_file` baca file → buffer cert.
3. `FUN_40016ee8("preloader", ...)` cari partisi **"preloader"** (hardcoded).
4. `FUN_4001023c` tulis cert ke partisi preloader (dengan validasi cert via `FUN_4003faf8/40040300`).

**Tidak ada panggilan `FUN_40038368/383b8` (policy check)** — beda dengan WRITE-PARTITION.

### Verifikasi low-level write: TIDAK enforce policy
- `PTR_FUN_4006c290` = `0x4000b0dc` → cuma panggil `FUN_40039a2c` (raw storage write) + update counter. **Tanpa policy check.**
- `PTR_FUN_4006c288` (read) = `0x4000b028`, `PTR_FUN_4006c298` (erase) = `0x40039ebc`.

### Struktur policy (dari FUN_400383b8 = get_policy_entry)
```
[1] hash_binding, [2] img_auth_required, [3] dl_forbidden, [8] offset, [0x10] length
```
- WRITE-PARTITION deny kalau `[3] dl_forbidden != 0` → "Security deny for [%s]".
- Cert path tulis ke "preloader" TANPA cek ini.

### Validasi cert (DUI cert)
- `FUN_40040300`: magic `0x4d4d4d` ("MMM"), walk entry (type field `*(short*)(puVar5+6)`), size per-entry dihitung dari data cert. `FUN_4003faf8`: size = `max(*(p+8), *(p+4)*4)`.

## KESIMPULAN
`WRITE-PRIVATE-CERT` = **write ke partisi "preloader" (biasanya dl_forbidden) TANPA policy check**.
Batasan: target partisi fixed "preloader", data harus lolos validasi DUI cert (magic 0x4d4d4d), offset tulis dari global cert-area. Bukan write-primitif arbitrary, tapi konfirmasi path skip-SLA.

## Audit policy-skip per handler (grep decompile)
| Handler | CMD | Policy check |
|---|---|---|
| 0x367c WRITE-PARTITION | ✅ ada |
| 0x3c68 WRITE-PARTITIONS | ✅ ada |
| 0x4600 WRITE-FLASH | ✅ ada |
| 0x51b4 ERASE-PARTITION | ✅ ada |
| 0x5414 ERASE-FLASH | ✅ ada |
| 0x5910 FLASH-ALL | ✅ ada |
| 0x63e8 FLASH-UPDATE | ✅ ada |
| 0x7674 WRITE-EFUSE | ✅ ada |
| 0x4ab0 READ-PARTITION | ❌ (read, wajar) |
| 0x4c80 READ-FLASH | ❌ (read) |
| 0x4f48 READ-PARTITION-TABLE | ❌ (read) |
| 0x7898 READ-EFUSE | ❌ (read) |
| **0x7d54 WRITE-PRIVATE-CERT** | ❌ **satu-satunya WRITE tanpa policy** |

## Format-string audit (pakai metodologi hack-skills)
- Sink: `FUN_4000a060` (log), `FUN_4000b6f4` (errlog→vsnprintf), `FUN_40013ae8` (mxml_err), `FUN_4000ebe8` (vsnprintf).
- 1495 call site dianalisis; semua pakai **format konstan** + user data sebagai arg `%s`. **Tidak ada format-string vuln.**
- Catatan: scan raw-byte menghasilkan false-positive di region data; yang valid (code region) semuanya aman.

## Lead exploit: panjang tulis cert TIDAK dibatesin
Flow `FUN_4001023c` (tulis cert):
1. `uVar3` = ukuran cert-area (dari global, FUN_4003faf8 / FUN_4003ffd0).
2. alloc `uVar3` → read `uVar3` byte dari preloader (offset 0) ke buffer.
3. Parse cert (`FUN_40040300` emmc / `FUN_4003fdb8` ufs) → set `local_8c` (offset tulis, dari data partisi).
4. `write(0, header, uVar3)` lalu **`write(local_8c, cert, local_70)`** di mana `local_70` = **ukuran file host** (kontrol penuh host).

**Tidak ada cek `local_8c + local_70 <= uVar3`** di decompile. → kalau host kirim cert file yang lolos magic-check tapi ukurannya > area cert, write bisa overflow ke data preloader lain.

### Konfirmasi ukuran cert-area (`FUN_4003ffd0`)
- Return `uVar3` = **0x800** atau **0x1000** (bukan dinamis), dari `cert[0x1a]==0x0e` & param_1.
- `write(local_8c, cert, local_70)` pakai `local_70` = ukuran file host → **panjang tulis TIDAK dibatesin 0x800/0x1000**.

### Low-level write `FUN_40039a2c` — ada "partial protect" (SBC)
- Cek `FUN_4000b7e4()` → kalau SBC partial-protect aktif, iterasi region proteksi & potong/skip write yang overlap region terproteksi.
- Cert-area preloader kemungkinan region writable (buat provisioning), tapi **perlu tes device** buat konfirmasi nggak kepotong SBC.

## Audit bug code-exec (mxml + parser lain) — HASIL: TIDAK ada bug bersih
- `FUN_40013540` (string buffer grow): aman, headroom 4 byte sebelum tulis UTF-8.
- `FUN_400132ec` (entity decode): buffer 64 byte, ada bound (0x3f).
- `FUN_40013018` (UTF-8 decode): standar.
- Attribute name/value parser (di `mxmlLoadString`): buffer terpisah + growable, aman.
- `FUN_400138d0` (mxmlAdd node): strdup, aman.
- `FUN_400146f4` (copy dispatcher): strncpy bounded (param_3-1).
- `FUN_400357d4` (escape filename HeapBait): fix 0xbf9 benar (max 0xbff, pas di buffer 0xc00).
- **Cert parser `FUN_40040300`**: cuma OOB **READ** (walk entry lewat cert file), write-nya bounded (offset tetap di buffer 0x800/0x1000). OOB read = leak, bukan code-exec (dan DA2 tanpa ASLR → leak kurang berguna).

→ mxml ini versi standar (well-audited), nggak ketemu 0-day baru.

## Catatan WRITE-PRIVATE-CERT di device A/B
- Handler cari partisi **"preloader"** (exact), tapi scatter CN7c cuma punya `preloader_a`/`preloader_b` (A/B).
- `FUN_40016ee8` pakai strncmp exact → kemungkinan **"No boot partition found"** (nggak match), alias perintah ini kemungkinan nggak jalan di device A/B ini.
- Kalau pun match → nulis preloader = hardbrick. Jadi **jangan dicoba**, dan kemungkinan malah gagal sendiri.

## Audit heap allocator + numeric parser
- Heap: free-list custom. free() = **single write** `[chunk+0x10] = size` (primitif HeapBait), chunk header `{selfref,size}` sebelum user ptr.
- `realloc` (`FUN_4000c724`) copy `new_size` byte dari buffer lama tanpa cek old_size → **OOB read** saat grow (leak, kurang berguna karena tanpa ASLR).
- `FUN_4000f834` (hex parser sederhana): **integer overflow** (akumulasi `*0x10` tanpa cek overflow). Dipakai di READ-FLASH (0x4c80, TANPA policy) & WRITE/ERASE (policy-gated). Impact: offset/length bisa wrap → paling banter OOB read di readback, bukan code-exec.
- `FUN_40010038` (strtoul): proper (ada cek overflow).

## Audit DA1 (first-stage, base 0x02000000)
- DA1 = codebase yang SAMA dengan DA2 (mxml, fp_read_host_file, cert handler, escape "Dest XML..." semua ada).
- **DA2 upload + hash validation** (`FUN_02000b04` BOOT-TO): SHA-256, panjang hash **fixed 0x20** (`FUN_02091484` set `*len=0x20`), banding byte-by-byte. → **Carbonara (hash-length bypass) SUDAH dipatch** (panjang nggak bisa dipaksa 0).
- `fp_read_host_file` DA1 (`FUN_0208fc4c`) = identik dengan DA2, chunk-read bounded. Escape (`FUN_0208fa84`) ada fix "Dest XML...".
- DAA/signature verify ("Transsion security_verify") **TIDAK ada di DA1** → challenge ada di DA2 (`FUN_40009b84`).

## STATUS LIVE (dicoba di device) — SET-BOOT-MODE path
- **Bypass DAA/SLA: BERHASIL** (patch `core/src/da/xml/protocol.rs` → `handle_sla()` return Ok early, skip dummy-signature). Bukti: partition info sukses, nggak lagi "No signer".
- **SET-BOOT-MODE=FASTBOOT: belum nyampe fastboot.** Handler DA2 `FUN_40007c28` → `FUN_40034f44` nulis register **`0x1c00a024` read-modify-write → `|3`**. Hasil: DA2 **reset balik ke preloader** (bukan fastboot).
- `lk.img` nggak referensi `0x1c00a024` langsung (kemungkinan PMIC wrapper / secure reg). Nilai "3" di device ini **bukan fastboot** (kemungkinan SW_REBOOT).
- DA1 JUGA punya `set_boot_mode` + `FASTBOOT` string → SET-BOOT-MODE juga ada di DA1 (mungkin harus di-set sebelum DA2 boot, atau register berbeda).
- NEXT: map boot-mode enum di `lk.img` (string `boot_mode` @ 0xcf123) buat tau nilai fastboot bener, atau cek handler SET-BOOT-MODE DA1.

## HASIL LIVE (terbaru) — flash DAA-locked
- `pgpt` / `download` berhasil lewat SLA (bypass client-side jalan), TAPI **partition table KOSONG**.
- `READ-PARTITION-TABLE` (FUN_40004f48) iterasi `_DAT_40090ce4` (count) + `_DAT_40090ce8` (array); keduanya **0** → GPT belum ke-load → flash baca ke-lock DAA.
- Kesimpulan: bypass SLA client-side **nggak cukup** — flash device tetap **DAA-locked** (butuh signature server yang mati, atau HeapBait yang udah patched).
- `SET-BOOT-MODE` (register 0x1c00a024) juga crash/reset DA2.

## LEAD TERAKHIR (belum kelar) — Preloader boot-mode "FASTBOOT"
File: `C:/CN7c/firmware/final_160SP03/preloader_raw.img` (base 0, ARM64, 872KB, code mulai ~0x200).
String penting di preloader:
- `0xaef45 'FASTBOOT'` — preloader punya boot mode FASTBOOT.
- `0x9f708 'Key is not detected, wait for 1500ms'` — deteksi tombol, window 1500ms.
- `0xa65cf 'download keys are pressed'` — deteksi tombol download.
- `0x9e7d4 'Power key boot!'`, `0x9a842 'no valid slot! boot_mode: %d'`.
- `0xa288a 'partition_get_active fail'` — preloader baca active slot dari partisi.

NEXT: gali fungsi boot-mode selection di preloader (xref string `FASTBOOT` 0xaef45 dan `boot_mode` 0x9a854) → cari register/tombol yang bikin preloader masuk FASTBOOT tanpa DAA. Tool: Ghidra headless (import preloader_raw.img sebagai raw ARM64, base 0x48000000 atau 0x0, code offset 0x200; pakai skipdata buat disasm), atau capstone.

## KESIMPULAN AKHIR
- Blocker nyata: **DAA (Transsion)**, challenge di DA2.
- BROM 64-bit (Kamakiri: alamat kosong), DA1 (Carbonara patched, hash fixed 0x20), DA2 (HeapBait patched, parser aman).
- Seluruh rantai BROM→DA1→DA2 di-hardening baik. Nggak ada bug code-exec bersih.
- **Jalur realistis & aman: auth berbayar Transsion, atau tunggu dukungan exploit MT6878 di penumbra/komunitas.**