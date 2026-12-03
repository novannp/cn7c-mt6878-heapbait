# Ringkasan run T5 terakhir (tanpa copy-paste da.log).
$Hub = "C:\CN7c\mt6878-cn7c"
$Latest = "$Hub\logs\t5_latest.json"
$Tsv = "$Hub\logs\t5_collect.tsv"

if (-not (Test-Path $Latest)) {
  Write-Host "Belum ada run: jalankan run_t5_tune.ps1 dulu." -ForegroundColor Yellow
  exit 1
}

Get-Content $Latest -Raw -Encoding UTF8 | ConvertFrom-Json | Format-List

Write-Host "`n--- 8 run terakhir (t5_collect.tsv) ---" -ForegroundColor Cyan
if (Test-Path $Tsv) {
  Get-Content $Tsv -Tail 8 -Encoding UTF8
}