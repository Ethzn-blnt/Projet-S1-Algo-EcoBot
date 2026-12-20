@echo off
cd /d "%~dp0"
gcc -std=c11 -O2 -Wall -Wextra -pedantic -I. tests/tests.c robot.c drone.c simulation.c -o tests.exe
if not errorlevel 1 tests.exe
if not errorlevel 1 gcc -std=c11 -O2 -Wall -Wextra -pedantic -I. main.c tests/boucle.c simulation.c robot.c drone.c -o boucle.exe
if not errorlevel 1 boucle.exe
if errorlevel 1 (
  echo Echec. Verifiez GCC MinGW-w64 64 bits et les fichiers du projet.
  pause
  exit /b 1
)
echo Tous les tests ont reussi.
pause
