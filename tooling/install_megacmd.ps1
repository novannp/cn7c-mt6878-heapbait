# Install MEGA CMD resmi (untuk import link + unduh resume).
$ErrorActionPreference = 'Stop'
$dest = "C:\CN7c\firmware\unduh\tools"
New-Item -ItemType Directory -Force -Path $dest | Out-Null
$setup = Join-Path $dest "MEGAcmdSetup64.exe"
$urls = @(
  "https://mega.nz/MEGAcmdSetup64.exe",
  "https://mega.io/staff/preview/megacmd/MEGAcmdSetup64.exe"
)

if (Test-Path "$env:LOCALAPPDATA\MEGAcmd\mega-get.bat") {
  Write-Host "MEGAcmd sudah terpasang." -ForegroundColor Green
  exit 0
}

foreach ($u in $urls) {
  try {
    Write-Host "Unduh: $u" -ForegroundColor Cyan
    Invoke-WebRequest -Uri $u -OutFile $setup -UseBasicParsing
    if ((Get-Item $setup).Length -gt 1MB) { break }
  } catch {
    Write-Host "Gagal: $_" -ForegroundColor Yellow
  }
}

if (-not (Test-Path $setup) -or (Get-Item $setup).Length -lt 1MB) {
  Write-Host "Unduh manual: https://mega.nz/cmd → Windows → simpan ke $setup" -ForegroundColor Red
  exit 1
}

Write-Host "Jalankan installer (silent)..." -ForegroundColor Cyan
Start-Process -FilePath $setup -ArgumentList "/S" -Wait
if (Test-Path "$env:LOCALAPPDATA\MEGAcmd\mega-get.bat") {
  Write-Host "OK. PATH: $env:LOCALAPPDATA\MEGAcmd" -ForegroundColor Green
} else {
  Write-Host "Installer selesai — restart PowerShell, cek mega-get.bat" -ForegroundColor Yellow
}