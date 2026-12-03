param([string]$MsysRoot = 'C:\msys64')
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$env:Path = "$MsysRoot\ucrt64\bin;$env:Path"
$sfml = "$MsysRoot\ucrt64\lib\cmake\SFML"
if (-not (Test-Path "$sfml\SFMLConfig.cmake")) { throw "SFML 3 not found: $sfml" }
cmake -S . -B build -G 'MinGW Makefiles' "-DSFML_DIR=$sfml"
if ($LASTEXITCODE -ne 0) { throw 'CMake configure failed' }
cmake --build build -j 8
if ($LASTEXITCODE -ne 0) { throw 'Build failed' }
ctest --test-dir build --output-on-failure
if ($LASTEXITCODE -ne 0) { throw 'Tests failed' }
Write-Host 'Build and tests complete. Run .\build\SnakeBreaker.exe'
