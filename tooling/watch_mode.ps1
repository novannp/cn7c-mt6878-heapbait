param([int]$Seconds = 180)
# Pantau port apa pun yang muncul: ADB, fastboot, MTK BROM/preloader, COM.
# Pakai: .\watch_mode.ps1 -Seconds 300  lalu colok USB / tekan combo.

$deadline = (Get-Date).AddSeconds($Seconds)
$seen = @{}
Write-Host "Nunggu device $Seconds detik. Colok USB / tekan combo sekarang... (Ctrl+C stop)"

while ((Get-Date) -lt $deadline) {
    $now = @()

    foreach ($l in (& adb devices 2>$null | Select-Object -Skip 1)) {
        if ($l -match '\t(device|offline|recovery|sideload|unauthorized)') { $now += "ADB      : $($l.Trim())" }
    }
    foreach ($l in (& fastboot devices 2>$null)) {
        if ($l.Trim()) { $now += "FASTBOOT : $($l.Trim())" }
    }
    foreach ($d in (Get-PnpDevice -PresentOnly -ErrorAction SilentlyContinue | Where-Object { $_.InstanceId -match 'VID_0E8D' })) {
        $now += "MTK      : $($d.FriendlyName) | $($d.InstanceId) | $($d.Status)"
    }
    foreach ($d in (Get-PnpDevice -PresentOnly -Class Ports -ErrorAction SilentlyContinue | Where-Object { $_.FriendlyName -notmatch 'Bluetooth' })) {
        $now += "COM      : $($d.FriendlyName)"
    }

    foreach ($line in $now) {
        if (-not $seen.ContainsKey($line)) {
            $seen[$line] = $true
            Write-Host ("[{0}] {1}" -f (Get-Date -Format 'HH:mm:ss'), $line) -ForegroundColor Green
        }
    }
    Start-Sleep -Milliseconds 1200
}
Write-Host "Selesai. Tidak ada device baru yang terdeteksi." -ForegroundColor Yellow
