# Preloader (Vol−) → crash → BROM → pgpt + auth. Satu jalan, serial COM.
param(
  [string]$AuthPath = "",
  [switch]$SkipCrash
)

$Hub   = "C:\CN7c\mt6878-cn7c"
$Stock = "C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin"
$Exe   = "$Hub\penumbra\target\debug\antumbra.exe"
$Auth1 = "$Hub\da\candidates\tecno.auth"
$Auth2 = "C:\CN7c\penumbra\da_candidates\REALME_MT6878.auth"

@(
  "CN7C_EXPLOIT", "HEAPBAIT_FORCE", "HEAPBAIT_V3", "HEAPBAIT_STAGE3",
  "CN7C_NO_EXPLOIT"
) | ForEach-Object { Remove-Item "Env:$_" -ErrorAction SilentlyContinue }

Set-Location "$Hub\penumbra"

$auth = $AuthPath
if (-not $auth) {
  if (Test-Path $Auth1) { $auth = $Auth1 } elseif (Test-Path $Auth2) { $auth = $Auth2 }
}
if (-not (Test-Path $auth)) {
  Write-Host "Auth tidak ada. Pakai: .\run_brom_baseline.ps1 -AuthPath C:\path\file.auth" -ForegroundColor Red
  exit 1
}

function Clear-AntumbraState {
  Remove-Item "$Hub\penumbra\.antumbra_state" -ErrorAction SilentlyContinue
}

if (-not $SkipCrash) {
  Write-Host @"

=== Langkah 1/2: CRASH ke BROM ===
  Matikan HP, cabut USB, tahan Vol−, colok → COM preloader (mis. COM13)

"@ -ForegroundColor Yellow
  Read-Host "Preloader siap, Enter untuk crash"
  Clear-AntumbraState
  & $Exe -b serial crash -v *>&1 | Tee-Object "$Hub\logs\brom_crash.txt"
  if ($LASTEXITCODE -ne 0) {
    Write-Host "Crash gagal — lihat $Hub\logs\brom_crash.txt" -ForegroundColor Red
    exit $LASTEXITCODE
  }
  Write-Host "Tunggu BROM (COM baru, mis. COM14)..." -ForegroundColor Gray
  Start-Sleep -Seconds 3
} else {
  Write-Host "Skip crash (-SkipCrash). Pastikan HP sudah di BROM." -ForegroundColor Gray
}

Write-Host "`n=== Langkah 2/2: BROM pgpt + auth ===" -ForegroundColor Cyan
Clear-AntumbraState
& $Exe -b serial -a $auth -d $Stock pgpt -v *>&1 | Tee-Object "$Hub\logs\brom_stock_da.txt"
Write-Host "Log crash: $Hub\logs\brom_crash.txt"
Write-Host "Log pgpt: $Hub\logs\brom_stock_da.txt"