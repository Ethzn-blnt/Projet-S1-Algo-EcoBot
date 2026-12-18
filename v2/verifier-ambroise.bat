@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra -pedantic -I. drone.c tests/individuels/ambroise.c -o essai-ambroise.exe
if errorlevel 1 goto echec
essai-ambroise.exe
if errorlevel 1 goto echec
pause
exit /b 0
:echec
echo Echec du test ou de la compilation.
pause
exit /b 1
