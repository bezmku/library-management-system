param(
  [string] $Demo = "linked_queue_demo"
)

$ErrorActionPreference = "Stop"
$AllowedDemos = @("linked_queue_demo", "singly_linked_list_demo")

if ($Demo -notin $AllowedDemos) {
  Write-Host "Usage: .\run_demo.ps1 [-Demo linked_queue_demo|singly_linked_list_demo]" -ForegroundColor Red
  exit 2
}

$ProjectDir = $PSScriptRoot
$BuildDir = Join-Path $ProjectDir "build"

& cmake -S $ProjectDir -B $BuildDir
if ($LASTEXITCODE -ne 0) {
  exit $LASTEXITCODE
}

& cmake --build $BuildDir --config Release --target $Demo
if ($LASTEXITCODE -ne 0) {
  exit $LASTEXITCODE
}

$ExecutableCandidates = @(
  (Join-Path $BuildDir "$Demo.exe"),
  (Join-Path (Join-Path $BuildDir "Release") "$Demo.exe"),
  (Join-Path (Join-Path $BuildDir "Debug") "$Demo.exe")
)
$Executable = $ExecutableCandidates |
  Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } |
  Select-Object -First 1

if (-not $Executable) {
  Write-Error "Could not find the built executable for $Demo under $BuildDir."
  exit 1
}

& $Executable
exit $LASTEXITCODE