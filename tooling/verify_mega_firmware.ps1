# Cek file unduhan Mega: harus ZIP (PK) atau 7z — bukan blob terenkripsi IDM.
param([Parameter(Mandatory)][string]$Path)

if (-not (Test-Path $Path)) { Write-Host "Tidak ada: $Path" -ForegroundColor Red; exit 1 }
$gb = [math]::Round((Get-Item $Path).Length / 1GB, 2)
Write-Host "File: $Path ($gb GB)" -ForegroundColor Cyan

$fs = [System.IO.File]::OpenRead($Path)
$buf = New-Object byte[] 4
[void]$fs.Read($buf, 0, 4)
$fs.Close()
$hex = [BitConverter]::ToString($buf)
Write-Host "Header: $hex"

$ok = $false
if ($buf[0] -eq 0x50 -and $buf[1] -eq 0x4B) {
  Write-Host "OK — ZIP (PK..)" -ForegroundColor Green
  $ok = $true
} elseif ($buf[0] -eq 0x37 -and $buf[1] -eq 0x7A) {
  Write-Host "OK — 7z" -ForegroundColor Green
  $ok = $true
} elseif ($buf[0] -eq 0x52 -and $buf[1] -eq 0x61) {
  Write-Host "OK — RAR" -ForegroundColor Green
  $ok = $true
} else {
  Write-Host @"

BUKAN arsip firmware — kemungkinan unduhan IDM dari link Mega langsung (data terenkripsi).
IDM tidak bisa dekripsi Mega. Hapus file ini, unduh lagi dengan:

  1. Browser + extension Mega (di halaman mega.nz/file/...)
  2. MEGAsync (import ke drive → download)
  3. MEGAcmd: .\fetch_mega_cn7c.ps1  (setelah mega-login)

"@ -ForegroundColor Red
}

if ($ok) {
  & "$PSScriptRoot\preflight_zip_auth.ps1" -ZipPath $Path
}
exit $(if ($ok) { 0 } else { 2 })