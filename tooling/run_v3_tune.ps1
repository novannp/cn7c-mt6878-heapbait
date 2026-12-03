# Satu run HeapBait v3 (wrap AIO, pkt ~0x40–0x60). Default: tanpa shape (baseline).
param(
  [string]$HdrOff = "0x30",
  [string]$Reg = "0x40002DA8",
  [string]$Dpc = "0x40090028",
  [int]$FnameLen = 240,
  [switch]$InlineShape,
  [switch]$TwoPhaseShape
)

$Hub = "C:\CN7c\mt6878-cn7c"
$DaLog = "$Hub\penumbra\da.log"
$Log = "$Hub\logs\run_heapbait_v3_$(Get-Date -Format 'yyyy-MM-dd_HH-mm-ss').txt"

Remove-Item Env:HEAPBAIT_T5, Env:HEAPBAIT_T5_NO_XX, Env:HEAPBAIT_V3_SHAPE_MODE -ErrorAction SilentlyContinue
$env:HEAPBAIT_V3 = "1"
$env:HEAPBAIT_FORCE = "1"
$env:HEAPBOOM_HDR_OFF = $HdrOff
$env:HEAPBAIT_REGFUNC1 = $Reg
$env:HEAPBAIT_DPC = $Dpc

if ($TwoPhaseShape) {
  $env:HEAPBAIT_V3_SHAPE_MODE = "two_phase"
  $env:HEAPBAIT_FNAME_SIZE = "$FnameLen"
  $env:HEAPBAIT_V3_SHAPE = "1"
} elseif ($InlineShape) {
  $env:HEAPBAIT_FNAME_SIZE = "$FnameLen"
  $env:HEAPBAIT_V3_SHAPE = "1"
} else {
  Remove-Item Env:HEAPBAIT_FNAME_SIZE, Env:HEAPBAIT_V3_SHAPE -ErrorAction SilentlyContinue
}

$daBefore = 0
if (Test-Path $DaLog) {
  $daBefore = @(Get-Content $DaLog -Encoding UTF8 -ErrorAction SilentlyContinue).Count
}

$shapeLbl = if ($TwoPhaseShape) { "two_phase:$FnameLen" }
elseif ($InlineShape) { "inline:$FnameLen" }
else { "off" }
Write-Host "v3 tune: hdr=$HdrOff reg=$Reg dpc=$Dpc shape=$shapeLbl" -ForegroundColor Cyan
& "$Hub\tooling\run_heapbait_v3.ps1" *>&1 | Tee-Object $Log
$exit = $LASTEXITCODE

$runText = Get-Content $Log -Raw -Encoding Unicode -ErrorAction SilentlyContinue
$status = if ($runText -match 'SET-HOST-INFO OK') { "HIT" }
elseif ($runText -match 'miss') { "MISS" }
else { "UNKNOWN" }

$uart = ""
if (Test-Path $DaLog) {
  $newDa = @(Get-Content $DaLog -Encoding UTF8 -ErrorAction SilentlyContinue | Select-Object -Skip $daBefore)
  foreach ($line in $newDa) {
    if ($line -match 'Download host file:|Read host file|protocol buffer overflow') {
      $s = $line.Trim()
      if ($s.Length -gt 100) { $s = $s.Substring(0, 100) + "..." }
      $uart += "$s | "
    }
  }
  $uart = $uart.TrimEnd(' |')
}

$pkt = ""
if ($runText -match 'pkt=0x([0-9A-Fa-f]+)') { $pkt = "0x$($Matches[1])" }

Write-Host "`n================ HASIL V3 ================" -ForegroundColor Cyan
Write-Host "Run log : $Log"
Write-Host "Status  : $status" -ForegroundColor $(if ($status -eq 'HIT') { 'Green' } else { 'Yellow' })
Write-Host "pkt     : $pkt"
Write-Host "UART    : $uart" -ForegroundColor DarkCyan
Write-Host "==========================================" -ForegroundColor Cyan

$shapeLog = 0
if ($InlineShape -or $TwoPhaseShape) { $shapeLog = $FnameLen }
$latest = @{
  time              = (Get-Date -Format "yyyy-MM-dd HH:mm:ss")
  run_log           = $Log
  status            = $status
  hdr_off           = $HdrOff
  pkt               = $pkt
  uart_aio          = $uart
  shape_fname_len   = $shapeLog
  shape_mode        = $shapeLbl
} | ConvertTo-Json -Compress
Set-Content "$Hub\logs\v3_latest.json" $latest -Encoding UTF8

exit $exit