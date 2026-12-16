@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra -pedantic -I. -Iraylib -fsyntax-only affichage.c graphique.c affichage_console.c
if errorlevel 1 goto echec
gcc -std=c11 -Wall -Wextra -pedantic -I. main.c tests/individuels/ethan.c -o essai-ethan.exe
if errorlevel 1 goto echec
essai-ethan.exe
if errorlevel 1 goto echec
pause
exit /b 0
:echec
echo Echec du test ou de la compilation.
pause
exit /b 1
