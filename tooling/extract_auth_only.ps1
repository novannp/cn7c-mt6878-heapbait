# Ekstrak hanya file .auth dari ZIP besar (tanpa unpack 12 GB penuh).
param(
  [Parameter(Mandatory)][string]$ZipPath,
  [string]$OutDir = "C:\CN7c\mt6878-cn7c\da\candidates\from_rom"
)

if (-not (Test-Path $ZipPath)) { throw "ZIP tidak ada: $ZipPath" }
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

Add-Type -AssemblyName System.IO.Compression.FileSystem
$z = [System.IO.Compression.ZipFile]::OpenRead($ZipPath)
$authEntries = @($z.Entries | Where-Object { $_.FullName -match '\.auth$' })
if ($authEntries.Count -eq 0) {
  $z.Dispose()
  Write-Host "Tidak ada .auth di ZIP — mirror strip." -ForegroundColor Red
  exit 1
}

foreach ($e in $authEntries) {
  $name = Split-Path $e.FullName -Leaf
  $dest = Join-Path $OutDir $name
  [System.IO.Compression.ZipFileExtensions]::ExtractToFile($e, $dest, $true)
  Write-Host "OK: $dest" -ForegroundColor Green
}
$z.Dispose()
Write-Host "Lanjut: .\find_auth_and_verify.ps1 -AuthPath `"$OutDir\$($authEntries[0].Name -replace '.*/','')""