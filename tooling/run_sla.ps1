# SlaWrap path — stock Tecno DA, no HEAPBAIT_FORCE.
$env:CN7C_EXPLOIT = "sla"
# Satu offset per boot (setelah miss, DA sering mati — jangan ladder dalam satu run).
if (-not $env:SLA_HDR) { $env:SLA_HDR = "58" }
$Hub = "C:\CN7c\mt6878-cn7c"
$Da = "C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin"
$Img = "C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img"
Set-Location "$Hub\penumbra"
& "$Hub\penumbra\target\debug\antumbra.exe" -b serial download vendor_boot_b $Img -d $Da -v *>&1 |
  Tee-Object "$Hub\logs\run_sla_last.txt"