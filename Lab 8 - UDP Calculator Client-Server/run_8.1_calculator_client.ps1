# Compiles and runs 8.1_calculator_client.c directly on native Windows (PowerShell).
# Usage: .\run_8.1_calculator_client.ps1 [args...]
# Requires gcc (e.g. MinGW-w64) on PATH.
$ErrorActionPreference = "Stop"
$dir = Split-Path -Parent $MyInvocation.MyCommand.Path
$src = Join-Path $dir "8.1_calculator_client.c"
$bin = Join-Path $env:TEMP "8.1_calculator_client.exe"
gcc -std=c17 -O2 -Wall -Wextra -Wpedantic -o $bin $src -lws2_32
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& $bin @args
