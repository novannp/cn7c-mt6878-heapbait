# HeapBait v3 — sesuai RE_CN7c_EXPLOIT.md (tanpa hakujoudai / sla_xml).
$env:HEAPBAIT_V3 = "1"
$env:HEAPBAIT_FORCE = "1"
if (-not $env:HEAPBOOM_HDR_OFF) { $env:HEAPBOOM_HDR_OFF = "0x58" }
$Hub = "C:\CN7c\mt6878-cn7c"
$Da = "C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin"
$Img = "C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img"
Set-Location "$Hub\penumbra"
& "$Hub\penumbra\target\debug\antumbra.exe" -b serial download vendor_boot_b $Img -d $Da -v *>&1 |
  Tee-Object "$Hub\logs\run_heapbait_v3_last.txt"