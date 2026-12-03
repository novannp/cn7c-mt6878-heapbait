# Preloader RAM: baca/tulis target_config (CN7c @ 0x1F80998) — TANPA upload DA.
# Mode: power off → Vol− → USB (COM preloader). Jangan pakai -d di sini.

$Hub = "C:\CN7c\mt6878-cn7c"
$Exe  = "$Hub\penumbra\target\debug\antumbra.exe"
$Addr = "0x1F80998"

@(
  "CN7C_EXPLOIT", "HEAPBAIT_FORCE", "HEAPBAIT_V3", "HEAPBAIT_STAGE3",
  "HEAPBOOM_HDR_OFF", "SLA_HDR", "SLA_MODE"
) | ForEach-Object { Remove-Item "Env:$_" -ErrorAction SilentlyContinue }

Set-Location "$Hub\penumbra"

if (-not (Test-Path $Exe)) {
  Write-Host "Build dulu: cargo build -p antumbra" -ForegroundColor Yellow
  cargo build -p antumbra
}

$Mode = $args[0]
if (-not $Mode) { $Mode = "show" }

switch ($Mode.ToLower()) {
  "read" {
    Write-Host "`n=== pl-read32 $Addr (sering TIMEOUT jika MemReadAuth=ON) ===" -ForegroundColor Cyan
    Write-Host "Lihat juga 'Target config raw' di banner init (cmd 0xD8)." -ForegroundColor Gray
    & $Exe -b serial pl-read32 $Addr -v *>&1 | Tee-Object "$Hub\logs\pl_read_target_config.txt"
  }
  "probe" {
    Write-Host "`n=== Probe: WDT 0x1c00b024 vs policy $Addr ===" -ForegroundColor Cyan
    & $Exe -b serial pl-read32 0x1c00b024 -v *>&1 | Tee-Object "$Hub\logs\pl_probe_wdt.txt"
    Write-Host "`n--- policy RAM ---" -ForegroundColor Cyan
    & $Exe -b serial pl-read32 $Addr -v *>&1 | Tee-Object -Append "$Hub\logs\pl_probe_wdt.txt"
  }
  "show" {
    Write-Host "`n=== GET_TARGET_CONFIG saja (aman, tanpa READ32) ===" -ForegroundColor Cyan
    & $Exe -b serial pl-config -v *>&1 | Tee-Object "$Hub\logs\pl_target_config_d8.txt"
  }
  "write0" {
    Write-Host "RISIKO: write32 target_config=0 — baca PRELOADER_DAA.md P1 dulu." -ForegroundColor Red
    $ok = Read-Host "Ketik YES untuk lanjut"
    if ($ok -ne "YES") { exit 1 }
    & $Exe -b serial pl-write32 $Addr 0 -v *>&1 | Tee-Object "$Hub\logs\pl_write_target_config_0.txt"
    Write-Host "`nPower-cycle HP, Vol−, colok lagi lalu tes prepatch:" -ForegroundColor Yellow
    Write-Host "  .\tooling\run_preloader_baseline.ps1   (hanya blok PREPATCH)" -ForegroundColor Gray
  }
  "verify" {
    Write-Host "`n=== Baca ulang setelah write ===" -ForegroundColor Cyan
    & $Exe -b serial pl-read32 $Addr -v
  }
  "prepatch" {
    $Prep = "$Hub\da\candidates\DA_BR_PREPATCH_20240704.bin"
    Write-Host "`n=== Upload prepatch DA (setelah write0 + power-cycle) ===" -ForegroundColor Yellow
    & $Exe -b serial -d $Prep pgpt -v *>&1 | Tee-Object "$Hub\logs\pl_prepatch_after_write0.txt"
  }
  default {
    Write-Host @"

Usage:
  .\run_pl_target_config.ps1 show      # disarankan dulu — cmd 0xD8 (tanpa READ32)
  .\run_pl_target_config.ps1 read       # coba RAM 0x1F80998 (sering timeout DAA)
  .\run_pl_target_config.ps1 probe     # WDT vs RAM
  .\run_pl_target_config.ps1 write0      # tulis 0 (konfirmasi YES)
  .\run_pl_target_config.ps1 verify     # baca lagi
  .\run_pl_target_config.ps1 prepatch   # pgpt + prepatch DA

Handshake target_config (BROM cmd) sudah di banner init — itu BUKAN sama dengan sel RAM $Addr.
"@ -ForegroundColor White
  }
}