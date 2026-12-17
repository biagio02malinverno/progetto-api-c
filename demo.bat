@echo off
rem Doppio click oppure da terminale: demo.bat   (opzionale: demo.bat -Righe 5000000)
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0demo.ps1" %*
pause
