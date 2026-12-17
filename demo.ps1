# Demo completa (Windows): compila, verifica l'esempio, genera i test grandi e misura i tempi.
# Uso:  .\demo.bat            (oppure: powershell -ExecutionPolicy Bypass -File demo.ps1)
#       .\demo.bat -Righe 5000000   per generare ed eseguire anche un test personalizzato
param([long]$Righe = 0)
$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot

if (-not (Get-Command gcc -ErrorAction SilentlyContinue)) {
    Write-Host "gcc non trovato. Installa MinGW-w64 (es. 'winget install BrechtSanders.WinLibs.POSIX.UCRT') e riapri il terminale." -ForegroundColor Red
    exit 1
}

New-Item -ItemType Directory -Force build, output | Out-Null

Write-Host "`n== 1. Compilazione ==" -ForegroundColor Cyan
gcc -O2 -Wall -o build/progetto-api.exe src/progetto-api.c
if ($LASTEXITCODE -ne 0) { exit 1 }
gcc -O2 -Wall -o build/genera_test.exe tools/genera_test.c
if ($LASTEXITCODE -ne 0) { exit 1 }
Write-Host "OK: build\progetto-api.exe, build\genera_test.exe"

Write-Host "`n== 2. Test di esempio (confronto con l'output atteso) ==" -ForegroundColor Cyan
cmd /c "build\progetto-api.exe < test\esempio.txt > output\esempio.out"
$diff = Compare-Object (Get-Content test\esempio.atteso) (Get-Content output\esempio.out)
if ($diff) { Write-Host "DIVERSO dall'atteso:" -ForegroundColor Red; $diff | Format-Table; exit 1 }
Write-Host "OK: output identico a test\esempio.atteso" -ForegroundColor Green

Write-Host "`n== 3. Generazione test grandi (solo se mancano) ==" -ForegroundColor Cyan
$tests = [ordered]@{ "piccolo" = 10000; "medio" = 100000; "grande" = 1000000; "enorme" = 3000000 }
if ($Righe -gt 0) { $tests["personalizzato"] = $Righe }
foreach ($t in $tests.Keys) {
    $file = "test\$t.txt"
    if (-not (Test-Path $file) -or $t -eq "personalizzato") {
        & build\genera_test.exe $tests[$t] $file 42
    } else { Write-Host "gia' presente: $file" }
}

Write-Host "`n== 4. Esecuzione e tempi ==" -ForegroundColor Cyan
$risultati = foreach ($t in $tests.Keys) {
    $in = "test\$t.txt"; $out = "output\$t.out"
    $sec = (Measure-Command { cmd /c "build\progetto-api.exe < $in > $out" }).TotalSeconds
    [pscustomobject]@{
        Test          = $t
        "Righe input" = $tests[$t]
        "MB input"    = [math]::Round((Get-Item $in).Length / 1MB, 1)
        "Secondi"     = [math]::Round($sec, 2)
        "Output in"   = $out
    }
}
$risultati | Format-Table -AutoSize
Write-Host "Prime righe di output\grande.out:"
Get-Content output\grande.out -TotalCount 8
