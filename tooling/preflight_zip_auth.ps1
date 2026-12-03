# Cek isi ZIP: ada .auth atau tidak (tanpa ekstrak penuh).
param(
  [Parameter(Mandatory)][string]$ZipPath
)

if (-not (Test-Path $ZipPath)) {
  Write-Host "File tidak ada: $ZipPath" -ForegroundColor Red
  exit 1
}

$gb = [math]::Round((Get-Item $ZipPath).Length / 1GB, 2)
Write-Host "ZIP: $ZipPath ($gb GB)" -ForegroundColor Cyan

Add-Type -AssemblyName System.IO.Compression.FileSystem
$z = [System.IO.Compression.ZipFile]::OpenRead($ZipPath)
$all = $z.Entries | ForEach-Object { $_.FullName }
$auth = $all | Where-Object { $_ -match '\.auth$' }
$hint = $all | Where-Object { $_ -match 'DA_BR|scatter|\.mxml$|download_agent' }
$z.Dispose()

if ($auth) {
  Write-Host "`nOK — auth ditemukan:" -ForegroundColor Green
  $auth | ForEach-Object { Write-Host "  $_" }
} else {
  Write-Host "`nTIDAK ADA .auth — mirror strip (sama seperti NaijaRom COCL)." -ForegroundColor Red
}
Write-Host "`nIndikator lain:" -ForegroundColor Gray
$hint | Select-Object -First 15 | ForEach-Object { Write-Host "  $_" }