# Compiles the program, runs every test in tests\, writes test_results.md
# Run from Developer PowerShell:
#   powershell -ExecutionPolicy Bypass -File .\run_tests.ps1
Set-Location $PSScriptRoot
if (-not (Get-Command cl -ErrorAction SilentlyContinue)) {
    Write-Host "cl not found. Open 'Developer PowerShell for VS' and try again."
    exit 1
}
New-Item -ItemType Directory -Force build | Out-Null

$src = Get-ChildItem src -Filter *.cpp | ForEach-Object FullName
cl /nologo /EHsc /W4 /Fobuild\ /Fe:build\matrix.exe $src
if ($LASTEXITCODE -ne 0) { Write-Host "Compile failed"; exit 1 }

$table = @("# Test results", "",
           "| Test | Operator | Expected | Actual | Result |",
           "|---|---|---|---|---|")
$passed = 0
$total = 0

foreach ($file in Get-ChildItem tests -Filter *_input.txt | Sort-Object Name) {
    $id = $file.Name.Replace("_input.txt", "")
    $lines = @(Get-Content $file.FullName)
    $expected = @(Get-Content "tests\${id}_expected.txt") -join "`n"

    # cmd does the < redirection, so the program reads the file like typed input
    $actual = @(cmd /c "build\matrix.exe < tests\$($file.Name)") -join "`n"

    $op = "-"
    if ($lines.Count -gt 1) { $op = $lines[1].Substring(0, 1) }

    $total++
    if ($actual -ceq $expected) { $result = "PASS"; $passed++ }
    else { $result = "FAIL" }

    # Keep very long values short in the table
    $shortE = $expected
    $shortA = $actual
    if ($shortE.Length -gt 60) { $shortE = $shortE.Substring(0, 57) + "..." }
    if ($shortA.Length -gt 60) { $shortA = $shortA.Substring(0, 57) + "..." }

    $table += "| $id | $op | $shortE | $shortA | $result |"
    Write-Host "$id $result"
}

if ($total -eq 0) { Write-Host "No tests found"; exit 1 }
$percent = [math]::Round(100.0 * $passed / $total, 1)
$table += ""
$table += "**Passed $passed of $total ($percent%)**"
$table | Set-Content test_results.md -Encoding UTF8
Write-Host "Passed $passed of $total ($percent%). See test_results.md"
if ($passed -ne $total) { exit 1 }
