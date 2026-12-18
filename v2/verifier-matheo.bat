@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra -pedantic -I. robot.c tests/individuels/matheo.c -o essai-matheo.exe
if errorlevel 1 goto echec
essai-matheo.exe
if errorlevel 1 goto echec
pause
exit /b 0
:echec
echo Echec du test ou de la compilation.
pause
exit /b 1
