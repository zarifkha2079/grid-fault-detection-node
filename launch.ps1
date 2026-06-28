$ErrorActionPreference = "Stop"

$PORT    = "COM3"
$BAUD    = 115200
$SKETCH  = "$PSScriptRoot\grid_fault_detector\grid_fault_detector.ino"
$BOARD   = "arduino:avr:mega"
$BRIDGE  = "$PSScriptRoot\bridge.py"
$DASH    = "$PSScriptRoot\dashboard.html"
$CLI     = "C:\Users\zarif\AppData\Local\Programs\arduino-cli\arduino-cli.exe"

$env:PATH = [System.Environment]::GetEnvironmentVariable("PATH","Machine") + ";" +
            [System.Environment]::GetEnvironmentVariable("PATH","User")    + ";" +
            "C:\Users\zarif\AppData\Local\Programs\arduino-cli"

# ── Kill any existing bridge ──────────────────────────────────────────
Get-Process python -ErrorAction SilentlyContinue |
    Where-Object { $_.CommandLine -like "*bridge.py*" } |
    Stop-Process -Force -ErrorAction SilentlyContinue

Write-Host "`n[1/3] Compiling and uploading sketch..." -ForegroundColor Cyan
& $CLI compile --fqbn $BOARD $PSScriptRoot\grid_fault_detector
if (-not $?) { Write-Host "Compile failed." -ForegroundColor Red; pause; exit 1 }

& $CLI upload --fqbn $BOARD --port $PORT $PSScriptRoot\grid_fault_detector
if (-not $?) { Write-Host "Upload failed." -ForegroundColor Red; pause; exit 1 }

Write-Host "[2/3] Starting serial bridge on $PORT..." -ForegroundColor Cyan
Start-Process python -ArgumentList "`"$BRIDGE`" --port $PORT --baud $BAUD" -WindowStyle Normal

Write-Host "[3/3] Opening dashboard..." -ForegroundColor Cyan
Start-Sleep -Seconds 2
Start-Process $DASH

Write-Host "`nDone. Dashboard is live at ws://localhost:8765" -ForegroundColor Green
