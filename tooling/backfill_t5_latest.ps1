# Isi uart_aio di t5_latest.json dari tail da.log (kalau collector kosong).
$Hub = "C:\CN7c\mt6878-cn7c"
$Latest = "$Hub\logs\t5_latest.json"
$DaLog = "$Hub\penumbra\da.log"
if (-not (Test-Path $Latest)) { exit 1 }
$j = Get-Content $Latest -Raw | ConvertFrom-Json
if ($j.uart_aio) { Get-Content $Latest | ConvertFrom-Json | Format-List; exit 0 }
$tail = Get-Content $DaLog -Tail 25 -Encoding UTF8
$parts = @()
foreach ($line in $tail) {
  if ($line -match 'Download host file:') {
    $s = $line
    if ($s.Length -gt 100) { $s = $s.Substring(0, 100) + "..." }
    $parts += $s
  }
  if ($line -match 'protocol buffer overflow') { $parts += "protocol buffer overflow" }
  if ($line -match 'Read host file failed') { $parts += $line.Trim() }
}
$j | Add-Member -NotePropertyName uart_aio -NotePropertyValue (($parts | Select-Object -Unique) -join " | ") -Force
$j | ConvertTo-Json -Compress | Set-Content $Latest -Encoding UTF8
Get-Content $Latest -Raw | ConvertFrom-Json | Format-List