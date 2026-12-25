# Build NetSpeedMonitor.exe via CMake
param([string]$Configuration = "Release")
$ErrorActionPreference = "Stop"
$root = $PSScriptRoot
Push-Location $root
try {
    cmake -S . -B build -G "Visual Studio 17 2022" -A x64
    if ($LASTEXITCODE -ne 0) { throw "cmake configure failed" }
    cmake --build build --config $Configuration
    if ($LASTEXITCODE -ne 0) { throw "cmake build failed" }
    Write-Host "Build OK: build\bin\$Configuration\NetSpeedMonitor.exe" -ForegroundColor Green
} finally {
    Pop-Location
}
