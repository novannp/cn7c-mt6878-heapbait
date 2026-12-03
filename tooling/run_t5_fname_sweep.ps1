# T16b: sweep source_file length untuk T5. Batas guard 16 byte; nama >16
# adalah eksperimen T16 (bisa memicu Dest XML file name buffer overflow).
param(
  [switch]$SkipBuild,
  [switch]$DryRun,
  [switch]$NoPrompt,
  [switch]$Oracle,
  [switch]$AllowLongFname,
  [switch]$NoXx,
  [int[]]$Lengths = @(0, 8, 16)
)

$Hub = "C:\CN7c\mt6878-cn7c"
$Tune = "$Hub\tooling\run_t5_tune.ps1"
$Manifest = "$Hub\penumbra\Cargo.toml"
$DaLog = "$Hub\penumbra\da.log"

Remove-Item Env:HEAPBAIT_T5_PREFIX,Env:HEAPBAIT_T5_FNAME_LEN,Env:HEAPBAIT_T5_SOURCE_FILE,Env:HEAPBAIT_T5_ALLOW_LONG_FNAME -ErrorAction SilentlyContinue

if (-not $AllowLongFname -and ($Lengths | Where-Object { $_ -gt 16 })) {
  Write-Host "Lengths >16 butuh -AllowLongFname; tanpa itu di luar batas aman T5." -ForegroundColor Red
  Write-Host "Default aman: -Lengths 0,8,16. Untuk eksperimen T16: -AllowLongFname -Lengths 0,32,64." -ForegroundColor Yellow
  exit 2
}

if (-not $SkipBuild) {
  cargo build -p antumbra --manifest-path $Manifest
  if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

foreach ($len in $Lengths) {
  $label = if ($len -eq 0) { "P0-ovf.bin" } else { "P-fname-$len" }
  Write-Host "`n======== T16b $label ========" -ForegroundColor Magenta
  Remove-Item "$Hub\penumbra\.hb_t5_tried" -ErrorAction SilentlyContinue

  $mark = Get-Item $DaLog -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Length
  if (-not $mark) { $mark = 0 }

  $params = @{
    Ladder   = "50"
    ProbeMax = $true
    MaxRuns  = 1
  }
  if ($Oracle) { $params.Oracle = $true }
  if ($AllowLongFname) { $params.AllowLongFname = $true }
  # Default: kirim XX/abort supaya DA keluar dari read_host_file sebelum probe.
  # -NoXx hanya untuk DA yang sudah mati; kalau dipakai saat DA hidup, probe
  # bisa dibaca sebagai data file -> protocol buffer overflow / InvalidAck.
  if ($NoXx) { $params.NoXx = $true }
  if ($len -gt 0) { $params.FnameLen = $len }

  if ($DryRun) {
    $pairs = ($params.GetEnumerator() | ForEach-Object { "-$($_.Key) $($_.Value)" }) -join ' '
    Write-Host "dry-run: & `"$Tune`" $pairs"
    continue
  }

  & $Tune @params
  $exit = $LASTEXITCODE

  & "$Hub\tooling\show_t5_latest.ps1" -ErrorAction SilentlyContinue

  if ($len -ne $Lengths[-1] -and -not $NoPrompt) {
    Write-Host "Power-cycle (Vol-) lalu Enter untuk lanjut..." -ForegroundColor Yellow
    Read-Host | Out-Null
  } elseif ($len -ne $Lengths[-1] -and $NoPrompt) {
    Write-Host "NoPrompt: tunggu 8s sebelum run berikutnya (power-cycle manual)." -ForegroundColor Yellow
    Start-Sleep -Seconds 8
  }

  if ($exit -ne 0) {
    Write-Host "Run exit $exit — lanjut baris berikutnya jika DA hidup." -ForegroundColor Yellow
  }
}