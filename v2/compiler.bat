@echo off
cd /d "%~dp0"
gcc -std=c11 -O2 -Wall -Wextra -pedantic main.c affichage.c affichage_console.c simulation.c robot.c drone.c -o EcoBots_console.exe
if not errorlevel 1 gcc -std=c11 -Wall -Wextra -pedantic -O2 -DVERSION_2D -Iraylib main.c graphique.c simulation.c robot.c drone.c raylib/libraylibdll.a -lopengl32 -lgdi32 -lwinmm -mwindows -o EcoBots_2D.exe
if errorlevel 1 (
  echo Echec. Verifiez GCC MinGW-w64 64 bits et les fichiers du projet.
  pause
  exit /b 1
)
echo Compilation terminee.
pause
