# Builds the program and all 6 unit tests with MSVC.
# Run from Developer PowerShell, in the MatrixProject folder:
#   powershell -ExecutionPolicy Bypass -File .\build.ps1
Set-Location $PSScriptRoot
if (-not (Get-Command cl -ErrorAction SilentlyContinue)) {
    Write-Host "cl not found. Open 'Developer PowerShell for VS' and try again."
    exit 1
}
New-Item -ItemType Directory -Force build | Out-Null

# All source files except main.cpp (each test has its own main)
$lib = Get-ChildItem src -Filter *.cpp | Where-Object Name -ne 'main.cpp' |
    ForEach-Object FullName

cl /nologo /EHsc /W4 /Fobuild\ /Fe:build\matrix.exe src\main.cpp $lib
if ($LASTEXITCODE -ne 0) { exit 1 }

foreach ($t in Get-ChildItem unit_tests -Filter test_*.cpp) {
    cl /nologo /EHsc /W4 /Fobuild\ "/Fe:build\$($t.BaseName).exe" $t.FullName $lib
    if ($LASTEXITCODE -ne 0) { exit 1 }
}
Write-Host "Build finished. Programs are in the build folder."
