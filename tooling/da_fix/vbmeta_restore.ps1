param([string]$Part = "vbmeta_a", [string]$File = "")
$bk = "D:\CN7c_backup\1694225634000281\2026-12-08--18-27-46_BP2A250605031A3_release-keys"
$map = @{ "vbmeta_a" = "$bk\vbmeta.emmc.win"; "vbmeta_system_a" = "$bk\vbmeta_system.emmc.win"; "vbmeta_vendor_a" = "$bk\vbmeta_vendor.emmc.win" }
if (-not $File) { $File = $map[$Part] }
$env:HEAPBAIT_T5="1"; $env:HEAPBAIT_FORCE="1"
$env:HEAPBAIT_CN7C_HEAPFIX_RAM="1"
$env:HEAPBAIT_FLASH_FORCE="1"
$env:HEAPBAIT_PRE_ERASE="YES"
$env:HEAPBAIT_FLASH_IMG=$File
$env:HEAPBAIT_FLASH_PART=$Part
$env:HEAPBAIT_WRITE_TIMEOUT_SEC="900"
foreach ($v in "HEAPBAIT_WRITE_PAD_LEN","HEAPBAIT_T5_RAMPATCH","HEAPBAIT_T5_PATCH_SRCNULL","HEAPBAIT_SKIP_GPT") {
  Remove-Item "Env:$v" -ErrorAction SilentlyContinue
}
Remove-Item "C:\CN7c\mt6878-cn7c\penumbra\.hb_t5_tried" -ErrorAction SilentlyContinue
Remove-Item "C:\CN7c\mt6878-cn7c\penumbra\.antumbra_state" -ErrorAction SilentlyContinue
$exe="C:\CN7c\mt6878-cn7c\penumbra\target\debug\antumbra.exe"
$da="C:\CN7c\mt6878-cn7c\da\stock\DA_BR_CN7c_success_2026-03-11.bin"
Set-Location "C:\CN7c\mt6878-cn7c\penumbra"
Write-Host "=== $Part <- $File ===" -ForegroundColor Cyan
& $exe -b serial download $Part $File -d $da -v --usb-log *>&1 |
  Tee-Object "C:\CN7c\mt6878-cn7c\tooling\da_fix\vbmeta_restore_$Part.txt"
