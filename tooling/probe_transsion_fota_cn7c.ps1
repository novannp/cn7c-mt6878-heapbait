# Probe URL publik fota-cdn.transsion.com untuk CN7c (tanpa unduh).
# Banyak link butuh URL dari protobuf/check-in — ini hanya pola umum.
$versions = @(
  '16.3.0.160SP03',
  '16.3.0.150SP09',
  '16.2.0.140SP06'
)
$codes = @('CN7c', 'CN7c-OP-M1', 'CN7c-OP', 'TECNO-CN7c', 'cn7c', 'cn7c_h788')

Write-Host "Probe fota-cdn.transsion.com (HEAD)..." -ForegroundColor Cyan
foreach ($c in $codes) {
  foreach ($v in $versions) {
    $u = "https://fota-cdn.transsion.com/ota/$c/$v/update.zip"
    try {
      $r = Invoke-WebRequest -Uri $u -Method Head -TimeoutSec 12 -UseBasicParsing
      $len = $r.Headers['Content-Length']
      Write-Host "OK $($r.StatusCode) len=$len  $u" -ForegroundColor Green
    } catch {
      $resp = $_.Exception.Response
      if ($resp -and $resp.StatusCode) {
        Write-Host "$([int]$resp.StatusCode)  $u" -ForegroundColor DarkGray
      } else {
        Write-Host "ERR $u" -ForegroundColor DarkGray
      }
    }
  }
}
Write-Host "`nOTA Google (160SP03 OP-M1 incremental, tanpa auth untuk flash):" -ForegroundColor Yellow
Write-Host "  https://android.googleapis.com/packages/ota-api/package/43969a5319f1e5b2027e7dc64dc5297d17adf3eb.zip"