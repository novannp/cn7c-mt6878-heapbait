# T15: sweep packet @ ladder 0x50, basis -NoXx -ProbeMax -Oracle (power-cycle tiap run).
# PERINGATAN: -NoXx tidak mengirim XX/abort; probe bisa masuk read_host_file
# dan memicu protocol buffer overflow / InvalidAck. Pakai hanya jika DA sudah mati.
param(
  [switch]$SkipBuild,
  [switch]$DryRun
)

$Hub = "C:\CN7c\mt6878-cn7c"
$Tune = "$Hub\tooling\run_t5_tune.ps1"
$Manifest = "$Hub\penumbra\Cargo.toml"

# Env tersisa dari sesi lama (mis. PREFIX=50) bisa bikin repair terpotong + free crash.
Remove-Item Env:HEAPBAIT_T5_PREFIX,Env:HEAPBAIT_T5_LADDER,Env:HEAPBAIT_T5_GUARD,Env:HEAPBAIT_T5_NO_XX,Env:HEAPBAIT_T5_PROBE_MAX,Env:HEAPBAIT_T5_ORACLE -ErrorAction SilentlyContinue

if (-not $SkipBuild) {
  cargo build -p antumbra --manifest-path $Manifest
  if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

$matrix = @(
  @{ Label = "P0-baseline" },
  @{ Label = "P1-f1k"; RepairFSize = "0x1000" },
  @{ Label = "P2-f20k"; RepairFSize = "0x20000" },
  @{ Label = "P3-root200"; RootSize = "0x200" },
  @{ Label = "P4-root1000"; RootSize = "0x1000" },
  @{ Label = "P5-c138"; C1Size = "0x38" }
)

foreach ($m in $matrix) {
  Write-Host "`n======== T15 $($m.Label) ========" -ForegroundColor Magenta
  Remove-Item "$Hub\penumbra\.hb_t5_tried" -ErrorAction SilentlyContinue

  $params = @{
    Ladder   = "50"
    NoXx     = $true
    ProbeMax = $true
    Oracle   = $true
    MaxRuns  = 1
  }
  if ($m.RepairFSize) { $params.RepairFSize = $m.RepairFSize }
  if ($m.RootSize) { $params.RootSize = $m.RootSize }
  if ($m.C1Size) { $params.C1Size = $m.C1Size }

  if ($DryRun) {
    $pairs = ($params.GetEnumerator() | ForEach-Object { "-$($_.Key) $($_.Value)" }) -join ' '
    Write-Host "dry-run: & `"$Tune`" $pairs"
    continue
  }

  & $Tune @params

  if ($m -ne $matrix[-1]) {
    Write-Host "Power-cycle (Vol-) lalu Enter untuk lanjut..." -ForegroundColor Yellow
    Read-Host
  }
}