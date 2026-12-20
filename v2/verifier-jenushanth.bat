@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra -pedantic -I. simulation.c tests/individuels/jenushanth.c -o essai-jenushanth.exe
if errorlevel 1 goto echec
essai-jenushanth.exe
if errorlevel 1 goto echec
pause
exit /b 0
:echec
echo Echec du test ou de la compilation.
pause
exit /b 1
