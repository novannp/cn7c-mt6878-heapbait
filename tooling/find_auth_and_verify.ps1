# Cari .auth, parse hw CN7c, cetak perintah antumbra siap pakai.
param(
  [string]$SearchRoot = "C:\CN7c\firmware\unduh\MXML",
  [string]$AuthPath = ""
)

$Hub = "C:\CN7c\mt6878-cn7c"
$parser = Join-Path $Hub "re\scripts\parse_tool_auth.py"
$Da = "C:\CN7c\mt6878-cn7c\da\candidates\142SP10_COCL\DA_BR.bin"
$Img = "C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img"
$out = Join-Path $Hub "da\candidates\cn7c_verified.auth"

$candidates = @()
if ($AuthPath -and (Test-Path $AuthPath)) {
  $candidates = @($AuthPath)
} else {
  $candidates = Get-ChildItem -Path $SearchRoot, "C:\CN7c", "$Hub\da" -Recurse -Filter *.auth -ErrorAction SilentlyContinue |
    Select-Object -ExpandProperty FullName -Unique
}

if ($candidates.Count -eq 0) {
  Write-Host "Tidak ada file .auth di $SearchRoot" -ForegroundColor Red
  exit 1
}

$best = $null
foreach ($p in $candidates) {
  Write-Host "`n--- $p ---" -ForegroundColor Cyan
  $text = & python $parser $p 2>&1 | Out-String
  Write-Host $text
  if ($text -match '1375|cn7c|h788' -and $text -notmatch '7024') {
    $best = $p
    break
  }
}

if (-not $best) {
  Write-Host "`nTidak ada auth yang cocok CN7c (0x1375)." -ForegroundColor Red
  exit 2
}

Copy-Item $best $out -Force
Write-Host "`nAuth disalin ke: $out" -ForegroundColor Green

$cmd = @"
# Preloader (Vol-), lalu:
cd C:\CN7c\mt6878-cn7c\penumbra
.\target\debug\antumbra.exe -b serial download vendor_boot_b `
  "$Img" `
  -d "$Da" `
  -a "$out" -v
"@

$gen = Join-Path $Hub "tooling\generated_flash_vendor_boot_b.ps1"
Set-Content -Path $gen -Value $cmd -Encoding UTF8
Write-Host "`nPerintah flash digenerate: $gen" -ForegroundColor Green
Write-Host $cmd