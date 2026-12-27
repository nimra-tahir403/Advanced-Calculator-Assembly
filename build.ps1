# Build & Run script for COAL Advanced Calculator (x86-64 FASM)
$ErrorActionPreference = "Stop"

$fasm = "C:\emu8086\fasm\FASM.EXE"
if (!(Test-Path $fasm)) {
    Write-Error "FASM.EXE not found at $fasm"
    exit 1
}

if (!(Test-Path "build")) {
    New-Item -ItemType Directory -Path "build" | Out-Null
}

Write-Host "[*] Assembling src\main.asm -> build\calculator.exe ..." -ForegroundColor Cyan
& $fasm "src\main.asm" "build\calculator.exe"
if ($LASTEXITCODE -ne 0) {
    Write-Error "Assembly failed!"
    exit $LASTEXITCODE
}

Write-Host "[+] Build successful! Launching Advanced Calculator..." -ForegroundColor Green
& ".\build\calculator.exe"
