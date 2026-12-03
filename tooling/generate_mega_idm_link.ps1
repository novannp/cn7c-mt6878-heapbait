# Generate URL langsung Mega untuk Internet Download Manager (IDM).
param(
  [string]$MegaLink = "https://mega.nz/file/Yx5BWA4T#FkbzwScf9S1pwNvh5E8WjD-1vsNtrOSNAyyeKq8sBwA",
  [string]$OutTxt = "C:\CN7c\firmware\unduh\MXML\mega_idm_url.txt"
)

$py = "C:\CN7c\mt6878-cn7c\tooling\mega_idm_link.py"
New-Item -ItemType Directory -Force -Path (Split-Path $OutTxt) | Out-Null

python $py $MegaLink -o $OutTxt
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

$url = Get-Content $OutTxt -Raw
$url = $url.Trim()
Set-Clipboard -Value $url
Write-Host "URL disalin ke clipboard + disimpan: $OutTxt" -ForegroundColor Green
Write-Host @"

PERINGATAN: Link langsung Mega + IDM biasanya menghasilkan file TERENKRIPSI
(bukan ZIP) — tidak bisa dipakai. Untuk ROM CN7c gunakan:
  - Browser unduh dari mega.nz (login)
  - MEGAsync import + download
  - .\fetch_mega_cn7c.ps1  (MEGAcmd, sudah terpasang)

Setelah unduh, verifikasi: .\verify_mega_firmware.ps1 -Path <file>

"@ -ForegroundColor Red