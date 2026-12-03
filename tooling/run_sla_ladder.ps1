# SlaWrap — satu hdr_off per sesi BROM (wajib power-cycle antar attempt).
$env:CN7C_EXPLOIT = "sla"
$Hub = "C:\CN7c\mt6878-cn7c"
$Da = "C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin"
$Img = "C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img"
$Exe = "$Hub\penumbra\target\debug\antumbra.exe"
Set-Location "$Hub\penumbra"

foreach ($o in 0x48, 0x58, 0x68, 0x78, 0x88, 0x98) {
    $env:SLA_HDR = "{0:X}" -f $o
    Write-Host "`n=== SLA_HDR=$env:SLA_HDR ===" -ForegroundColor Cyan
    & $Exe -b serial download vendor_boot_b $Img -d $Da -v *>&1 | Tee-Object "$Hub\logs\sla_$($o.ToString('x')).txt"
    if ($LASTEXITCODE -eq 0) {
        Write-Host "OK — exploit + flash path jalan" -ForegroundColor Green
        break
    }
    Write-Host "Miss — cabut USB / power HP, masuk BROM lagi, lalu Enter..." -ForegroundColor Yellow
    Read-Host
}