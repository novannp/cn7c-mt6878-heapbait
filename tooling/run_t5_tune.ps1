# Satu run T5 dengan env tweak; selalu dari folder tooling.
# Contoh: .\run_t5_tune.ps1 -RepairFSize 0x1000
#         .\run_t5_tune.ps1 -Reg 0x40002DA4
#         .\run_t5_tune.ps1 -ProbeMax -Ladder 50 -ChainLoop -ForceFlash
param(
  [string]$Ladder = "50",
  [string]$Reg = "0x40002DA8",
  [string]$Gate = "",
  [switch]$Marker,
  [string]$RepairFSize = "",
  [string]$Guard = "",
  [string]$Prefix = "",
  [switch]$NoXx,
  [switch]$HostErr,
  [switch]$DeferErr,
  [int]$PreErrMs = 0,
  [int]$PreXxMs = 0,
  [int]$ProbeMs = 0,
  [int]$TeardownMs = 0,
  [switch]$ProbeMax,
  [switch]$Race,
  [int]$PostXxMs = 0,
  [string]$RootSize = "",
  [string]$C1Size = "",
  [int]$PostStreamMs = 0,
  [switch]$Oracle,
  [switch]$Ref,
  [switch]$ChainLoop,
  [switch]$ForceFlash,
  [int]$Nodes = 0,
  [string]$SourceFile = "",
  [int]$FnameLen = 0,
  [switch]$AllowLongFname,
  [int]$MaxRuns = 1,
  [string]$Da = "",
  [string]$Img = "",
  [string]$Part = ""
)

$Hub = "C:\CN7c\mt6878-cn7c"
$Runner = "$Hub\tooling\run_heapbait_t5.ps1"

Remove-Item Env:HEAPBAIT_T5_REPAIR_F_SIZE,Env:HEAPBAIT_T5_GATE,Env:HEAPBAIT_T5_GUARD,Env:HEAPBAIT_T5_PREFIX,Env:HEAPBAIT_T5_ROOT_SIZE,Env:HEAPBAIT_T5_C1_SIZE,Env:HEAPBAIT_T5_NODES,Env:HEAPBAIT_T5_SOURCE_FILE,Env:HEAPBAIT_T5_FNAME_LEN,Env:HEAPBAIT_T5_ALLOW_LONG_FNAME,Env:HEAPBAIT_T5_NO_XX,Env:HEAPBAIT_T5_HOST_ERR,Env:HEAPBAIT_T5_DEFER_ERR,Env:HEAPBAIT_T5_PRE_ERR_MS,Env:HEAPBAIT_T5_PRE_XX_MS,Env:HEAPBAIT_T5_PROBE_MS,Env:HEAPBAIT_T5_TEARDOWN_MS,Env:HEAPBAIT_T5_PROBE_MAX,Env:HEAPBAIT_T5_SKIP_DRAIN,Env:HEAPBAIT_T5_RACE,Env:HEAPBAIT_T5_POST_XX_MS,Env:HEAPBAIT_T5_POST_STREAM_MS,Env:HEAPBAIT_T5_ORACLE,Env:HEAPBAIT_T5_REF,Env:HEAPBAIT_T5_MODE,Env:HEAPBAIT_T5_CHAIN_LOOP,Env:HEAPBAIT_T5_RAMPATCH,Env:HEAPBAIT_T5_RAMPATCH_VA,Env:HEAPBAIT_T5_RAMPATCH_VAL,Env:HEAPBAIT_FLASH_FORCE,Env:HEAPBAIT_PRE_ERASE,Env:HEAPBAIT_INLINE_FLASH_ATTEMPTED,Env:HEAPBAIT_CLI_DOWNLOAD_AFTER_INLINE -ErrorAction SilentlyContinue

# Oracle reachability: type-5 `blr` memanggil logger dengan x0 = node+0x30.
# Kalau UART menampilkan string rodata ini, fake node benar-benar dieksekusi.
if ($Marker) {
  $Reg = '0x4000A060'
  $Gate = '0x4005499A' # "CMD:WRITE-PARTITION"
}

$env:HEAPBAIT_REGFUNC1 = $Reg
if ($Gate) { $env:HEAPBAIT_T5_GATE = $Gate }
if ($RepairFSize) { $env:HEAPBAIT_T5_REPAIR_F_SIZE = $RepairFSize }
if ($Guard) { $env:HEAPBAIT_T5_GUARD = $Guard }
if ($Prefix) { $env:HEAPBAIT_T5_PREFIX = $Prefix }
if ($NoXx) {
  $env:HEAPBAIT_T5_NO_XX = '1'
  Write-Host "PERINGATAN: -NoXx melewati XX/drain; probe bisa dibaca sebagai data read_host_file -> protocol buffer overflow / InvalidAck." -ForegroundColor Yellow
  Write-Host "Gunakan -NoXx hanya jika DA sudah mati; untuk T5 hidup, biarkan abort XX aktif." -ForegroundColor Yellow
}
if ($HostErr) { $env:HEAPBAIT_T5_HOST_ERR = '1' }
if ($DeferErr) { $env:HEAPBAIT_T5_DEFER_ERR = '1' }
if ($PreErrMs -gt 0) { $env:HEAPBAIT_T5_PRE_ERR_MS = "$PreErrMs" }
if ($PreXxMs -gt 0) { $env:HEAPBAIT_T5_PRE_XX_MS = "$PreXxMs" }
if ($ProbeMs -gt 0) { $env:HEAPBAIT_T5_PROBE_MS = "$ProbeMs" }
if ($TeardownMs -gt 0) { $env:HEAPBAIT_T5_TEARDOWN_MS = "$TeardownMs" }
if ($ProbeMax) { $env:HEAPBAIT_T5_PROBE_MAX = '1' }
if ($Race) { $env:HEAPBAIT_T5_RACE = '1' }
if ($PostXxMs -gt 0) { $env:HEAPBAIT_T5_POST_XX_MS = "$PostXxMs" }
if ($RootSize) { $env:HEAPBAIT_T5_ROOT_SIZE = $RootSize }
if ($C1Size) { $env:HEAPBAIT_T5_C1_SIZE = $C1Size }
if ($PostStreamMs -gt 0) { $env:HEAPBAIT_T5_POST_STREAM_MS = "$PostStreamMs" }
if ($Oracle) { $env:HEAPBAIT_T5_ORACLE = '1' }
if ($Ref) { $env:HEAPBAIT_T5_MODE = 'ref' }
if ($ChainLoop) { $env:HEAPBAIT_T5_CHAIN_LOOP = '1' }
if ($ForceFlash) {
  # Inline flash 64 MiB setelah HIT. Repair F auto dihitung dari ukuran image
  # (lihat repair_f_size di heapbait_t5.rs) kecuali -RepairFSize diberikan.
  $env:HEAPBAIT_FLASH_FORCE = '1'
  # DA2 stock memakai pointer source_file mentah setelah erase; erase menimpa
  # buffer XML -> nama file jadi kosong. Partisi sudah ter-erase dari run
  # sebelumnya, jadi lewati erase di jalur paksa ini.
  $env:HEAPBAIT_PRE_ERASE = 'NO'
  # Stub heap: patch RAM 0x4000C884 (cbz->b) sebelum teardown T5, lalu
  # `b reg_func1`. Ini pengganti ExtWriteMem yang tidak tersedia di DA2 stock.
  $env:HEAPBAIT_T5_RAMPATCH = '1'
  Write-Host "ForceFlash: inline flash AKTIF; pre_erase=NO; rampatch stub 0x4000C884; repair F auto dari ukuran image (atau -RepairFSize)." -ForegroundColor Yellow
}
if ($Nodes -gt 0) { $env:HEAPBAIT_T5_NODES = "$Nodes" }
if ($SourceFile) { $env:HEAPBAIT_T5_SOURCE_FILE = $SourceFile }
if ($FnameLen -gt 0) { $env:HEAPBAIT_T5_FNAME_LEN = "$FnameLen" }
if ($AllowLongFname) { $env:HEAPBAIT_T5_ALLOW_LONG_FNAME = '1' }

# CN7c: source_file >16 byte di luar batas aman T5; nama panjang bisa memicu
# `Dest XML file name buffer overflow`. `protocol buffer overflow` di
# read_host_file adalah masalah kontrak chunk/probe, bukan nama file.
if ($FnameLen -gt 16 -and -not $AllowLongFname) {
  Write-Host "FnameLen $FnameLen > 16: di luar batas aman T5; nama panjang bisa memicu Dest XML file name buffer overflow." -ForegroundColor Red
  Write-Host "Pakai -FnameLen 0 (ovf.bin) atau <=16. Untuk eksperimen T16: tambah -AllowLongFname." -ForegroundColor Yellow
  exit 2
}

Write-Host "T5 tune: reg=$Reg gate=$Gate marker=$Marker no_xx=$NoXx ref=$Ref chain_loop=$ChainLoop nodes=$Nodes fname_len=$FnameLen allow_long=$AllowLongFname oracle=$Oracle ladder=$Ladder" -ForegroundColor Cyan
$runnerArgs = @{
  Ladder  = $Ladder
  MaxRuns = $MaxRuns
}
if ($Da)  { $runnerArgs.Da = $Da }
if ($Img) { $runnerArgs.Img = $Img }
if ($Part) { $runnerArgs.Part = $Part }
& $Runner @runnerArgs