@echo off
rem Doppio click: compila il programma e lo esegue sul file test\input.txt (1000 righe)
cd /d "%~dp0"
where gcc >nul 2>nul || (echo gcc non trovato: installa MinGW-w64 con "winget install BrechtSanders.WinLibs.POSIX.UCRT" & pause & exit /b 1)
if not exist build mkdir build

echo == Compilazione di src\progetto-api.c ==
gcc -O2 -o build\progetto-api.exe src\progetto-api.c
if errorlevel 1 (echo ERRORE di compilazione & pause & exit /b 1)

echo == Esecuzione su test\input.txt ==
build\progetto-api.exe < test\input.txt > build\output.txt
type build\output.txt

echo.
echo == Confronto con test\input.atteso ==
fc /w test\input.atteso build\output.txt >nul
if errorlevel 1 (echo DIVERSO dall'output atteso: confronta build\output.txt con test\input.atteso) else (echo OK: tutte le 1000 risposte sono uguali a quelle attese)
pause
