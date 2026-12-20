@echo off
cd /d "%~dp0"
gcc -std=c11 -I. -Iraylib tests/captures.c graphique.c simulation.c robot.c drone.c raylib/libraylibdll.a -lopengl32 -lgdi32 -lwinmm -o captures.exe
if not errorlevel 1 captures.exe
if errorlevel 1 (
  echo Echec. Verifiez GCC MinGW-w64 64 bits et les fichiers du projet.
  pause
  exit /b 1
)
echo Compilation terminee.
pause
