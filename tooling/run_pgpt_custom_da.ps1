# Preloader (Vol−) → pgpt dengan DA custom. Default: DA dari MXML 142SP10 COCL.
param(
  [string]$DaPath = "C:\CN7c\mt6878-cn7c\da\candidates\142SP10_COCL\DA_BR.bin",
  [string]$LogName = "preloader_custom_da"
)

$Hub = "C:\CN7c\mt6878-cn7c"
$Exe = "$Hub\penumbra\target\debug\antumbra.exe"

if (-not (Test-Path $DaPath)) {
  Write-Host "DA tidak ada: $DaPath" -ForegroundColor Red
  exit 1
}

@(
  "CN7C_EXPLOIT", "HEAPBAIT_FORCE", "HEAPBAIT_V3", "HEAPBAIT_STAGE3",
  "CN7C_NO_EXPLOIT", "SLA_HDR", "SLA_MODE"
) | ForEach-Object { Remove-Item "Env:$_" -ErrorAction SilentlyContinue }

$h = (Get-FileHash $DaPath -Algorithm SHA256).Hash
Write-Host "DA: $DaPath" -ForegroundColor Gray
Write-Host "SHA256: $h" -ForegroundColor Gray
Write-Host "`nHP: mati → Vol− → USB (preloader). Enter..." -ForegroundColor Yellow
Read-Host

Set-Location "$Hub\penumbra"
& $Exe -b serial pgpt -d $DaPath -v *>&1 | Tee-Object "$Hub\logs\$LogName.txt"
Write-Host "Log: $Hub\logs\$LogName.txt"