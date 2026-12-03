# BROM satu sesi: auth sekali + READ32 WDT + policy (hindari 0x1d0c).
param(
  [string]$AuthPath = "",
  [switch]$SkipCrash
)

$Hub = "C:\CN7c\mt6878-cn7c"
$Exe = "$Hub\penumbra\target\debug\antumbra.exe"
$Auth1 = "$Hub\da\candidates\tecno.auth"
$Auth2 = "C:\CN7c\penumbra\da_candidates\REALME_MT6878.auth"

Set-Location "$Hub\penumbra"
Remove-Item ".antumbra_state" -ErrorAction SilentlyContinue

$auth = $AuthPath
if (-not $auth) {
  if (Test-Path $Auth1) { $auth = $Auth1 } elseif (Test-Path $Auth2) { $auth = $Auth2 }
}
if (-not (Test-Path $auth)) { Write-Host "Butuh -AuthPath" -ForegroundColor Red; exit 1 }

if (-not $SkipCrash) {
  Write-Host "Preloader Vol−, Enter → crash BROM" -ForegroundColor Yellow
  Read-Host
  Remove-Item ".antumbra_state" -ErrorAction SilentlyContinue
  & $Exe -b serial crash -v
  Start-Sleep -Seconds 3
}

Remove-Item ".antumbra_state" -ErrorAction SilentlyContinue
Write-Host "`n=== BROM pl-brom-probe (auth + READ32 x2, satu proses) ===" -ForegroundColor Cyan
& $Exe -b serial -a $auth pl-brom-probe -v *>&1 | Tee-Object "$Hub\logs\brom_mem_probe.txt"