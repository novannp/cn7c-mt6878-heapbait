# Unduh ROM CN7c dari Mega: import ke cloud (hindari quota link) lalu mega-get + preflight .auth
param(
  [string]$MegaLink = "https://mega.nz/file/Yx5BWA4T#FkbzwScf9S1pwNvh5E8WjD-1vsNtrOSNAyyeKq8sBwA",
  [string]$LocalDir = "C:\CN7c\firmware\unduh\MXML",
  [string]$CloudFolder = "/CN7c_import",
  [switch]$DirectGetOnly,
  [switch]$SkipPreflight
)

$MegaBin = "$env:LOCALAPPDATA\MEGAcmd"
$get = Join-Path $MegaBin "mega-get.bat"
$import = Join-Path $MegaBin "mega-import.bat"
$ls = Join-Path $MegaBin "mega-ls.bat"
$whoami = Join-Path $MegaBin "mega-whoami.bat"

function Invoke-MegaBat($bat, [string[]]$args) {
  if (-not (Test-Path $bat)) { throw "Tidak ada $bat — jalankan .\install_megacmd.ps1" }
  $quoted = ($args | ForEach-Object { if ($_ -match '\s') { "`"$_`"" } else { $_ } }) -join ' '
  cmd.exe /c "`"$bat`" $quoted"
}

New-Item -ItemType Directory -Force -Path $LocalDir | Out-Null
$env:PATH = "$MegaBin;$env:PATH"

Write-Host "=== Cek login Mega ===" -ForegroundColor Cyan
if (Test-Path $whoami) {
  $id = Invoke-MegaBat $whoami @()
  if ($id -match 'Not logged|ERR') {
    Write-Host "Belum login. Jalankan di PowerShell:" -ForegroundColor Yellow
    Write-Host "  mega-login EMAIL KATA_SANDI" -ForegroundColor White
    Write-Host "Lalu ulangi skrip ini." -ForegroundColor Yellow
    exit 2
  }
  Write-Host $id
}

if (-not $DirectGetOnly) {
  Write-Host "`n=== Import link ke cloud ($CloudFolder) — mengurangi quota link publik ===" -ForegroundColor Cyan
  Invoke-MegaBat $import @($MegaLink, $CloudFolder)
  Write-Host "Tunggu import selesai (bisa beberapa menit untuk ~12 GB)..." -ForegroundColor Gray
  Start-Sleep -Seconds 5
  if (Test-Path $ls) {
    Write-Host "`nIsi cloud:" -ForegroundColor Gray
    Invoke-MegaBat $ls @($CloudFolder, "-l")
  }
  $cloudPath = "$CloudFolder"
  Write-Host "`n=== Unduh ke disk (antrean, bisa resume saat quota reset) ===" -ForegroundColor Cyan
  Invoke-MegaBat $get @($cloudPath, $LocalDir, "-m", "-q")
} else {
  Write-Host "`n=== Unduh langsung dari link (raw) ===" -ForegroundColor Yellow
  Invoke-MegaBat $get @($MegaLink, $LocalDir, "-q", "--ignore-quota-warn")
}

Write-Host @"

Unduhan di-background MEGAcmd. Cek progress:
  mega-transfers

Folder: $LocalDir
Setelah selesai, jalankan:
  .\find_auth_and_verify.ps1 -SearchRoot "$LocalDir"

"@ -ForegroundColor Green

if (-not $SkipPreflight) {
  $zips = Get-ChildItem $LocalDir -Filter *.zip -ErrorAction SilentlyContinue | Sort-Object LastWriteTime -Descending
  foreach ($z in $zips) {
    if ($z.Length -lt 100MB) { continue }
    & "$PSScriptRoot\preflight_zip_auth.ps1" -ZipPath $z.FullName
    break
  }
}