# Bangun DA_BR_heapfix.bin dari stock resmi (tanpa menyentuh penumbra patch-da).
param(
  [string]$StockDa = "C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin"
)

$Here = Split-Path -Parent $MyInvocation.MyCommand.Path
$Out = Join-Path $Here "DA_BR_heapfix.bin"
$Verify = Join-Path $Here "verify_heapfix.py"
$Apply = Join-Path $Here "apply_heapfix_to_da.py"

if (-not (Test-Path $StockDa)) {
  Write-Host "Stock DA tidak ada: $StockDa" -ForegroundColor Red
  exit 1
}

Write-Host "1/2 verify_heapfix (decomp + disasm live)..." -ForegroundColor Cyan
python $Verify
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "2/2 apply_heapfix_to_da + hash DA1..." -ForegroundColor Cyan
python $Apply $StockDa $Out
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "Siap: $Out" -ForegroundColor Green
Write-Host "Pakai: .\run_heapbait_t5.ps1  (default -Da ke file ini)" -ForegroundColor Gray