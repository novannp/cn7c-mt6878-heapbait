# Baseline preloader: stock DA harus lolos pgpt; prepatch harus 0x7024 (tanpa exploit).
$Hub = "C:\CN7c\mt6878-cn7c"
$Stock = "C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin"
$Prep  = "$Hub\da\candidates\DA_BR_PREPATCH_20240704.bin"
$Exe   = "$Hub\penumbra\target\debug\antumbra.exe"
Set-Location "$Hub\penumbra"

# Jangan biarkan run_sla / heapbait mengotori sesi pgpt (sisa env = SlaWrap + DA mati).
@(
  "CN7C_EXPLOIT", "HEAPBAIT_FORCE", "HEAPBAIT_V3", "HEAPBAIT_STAGE3",
  "HEAPBOOM_HDR_OFF", "SLA_HDR", "SLA_MODE"
) | ForEach-Object { Remove-Item "Env:$_" -ErrorAction SilentlyContinue }

Write-Host "`n=== STOCK DA_BR ===" -ForegroundColor Cyan
& $Exe -b serial pgpt -d $Stock -v *>&1 | Tee-Object "$Hub\logs\preloader_stock_da.txt"
if ($LASTEXITCODE -ne 0) {
  Write-Host "Stock gagal — cek env exploit / power-cycle HP lalu ulangi stock saja." -ForegroundColor Red
}

Write-Host "`nPrepatch butuh fresh preloader — power off, Vol-, colok, Enter..." -ForegroundColor Yellow
Read-Host

Write-Host "`n=== PREPATCH (expect 7024) ===" -ForegroundColor Yellow
& $Exe -b serial pgpt -d $Prep -v *>&1 | Tee-Object "$Hub\logs\preloader_prepatch_da.txt"