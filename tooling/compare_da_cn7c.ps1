# Bandingkan DA_BR.bin (ukuran + SHA256).
param(
  [string[]]$Paths = @(
    "C:\CN7c\mt6878-cn7c\da\candidates\140SP06_mega\DA_BR.bin",
    "C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin",
    "C:\CN7c\mt6878-cn7c\da\candidates\142SP10_COCL\DA_BR.bin"
  )
)
foreach ($p in $Paths) {
  if (-not (Test-Path $p)) { Write-Host "SKIP (missing): $p" -ForegroundColor DarkGray; continue }
  $h = (Get-FileHash $p -Algorithm SHA256).Hash
  Write-Host "$(Split-Path $p -Leaf) [$((Get-Item $p).Length) bytes]"
  Write-Host "  $p"
  Write-Host "  $h`n" -ForegroundColor Gray
}