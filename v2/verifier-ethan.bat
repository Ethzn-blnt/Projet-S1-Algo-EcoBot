@echo off
setlocal
cd /d "%~dp0"
set "C=gcc -std=c11 -Wall -Wextra -pedantic -I."
set "T=tests/individuels"
set "R=raylib/libraylibdll.a -lopengl32 -lgdi32 -lwinmm"

echo === EcoBots - M4-19 - Validation de l'interface ===
echo [1/4] Gestion du temps et des modes
%C% main.c %T%/ethan.c -o essai-ethan.exe
if errorlevel 1 goto echec
.\essai-ethan.exe
if errorlevel 1 goto echec

echo [2/4] Menu, pause, victoire et rejeu avec le moteur de test
%C% -DVERSION_2D main.c %T%/test_ecrans.c %T%/test_rejeu.c -o test_rejeu.exe
if errorlevel 1 goto echec
.\test_rejeu.exe
if errorlevel 1 goto echec

echo [3/4] Console et clavier
%C% affichage.c affichage_console.c %T%/test_clavier.c %T%/zones_test.c -o test_clavier.exe
if errorlevel 1 goto echec
rem test_console.c fournit lui-meme prioritaire().
%C% affichage.c affichage_console.c %T%/test_console.c -o test_console.exe
if errorlevel 1 goto echec
.\test_console.exe --auto >nul
if errorlevel 1 goto echec
echo OK : 4 affichages, grille conservee et centre intact.

echo [4/4] Compilation des essais Raylib
for %%N in (fenetre flotte scan tableau) do (
    %C% -Iraylib graphique.c %T%/test_%%N.c %T%/zones_test.c %R% -o test_%%N.exe
    if errorlevel 1 goto echec
)
%C% -DVERSION_2D -Iraylib main.c graphique.c %T%/test_ecrans.c %T%/zones_test.c %R% -o test_ecrans.exe
if errorlevel 1 goto echec

echo OK : 9 programmes compiles, 3 tests automatiques reussis.
echo Les 5 fenetres Raylib et le clavier se verifient separement.
if not exist raylib.dll echo Attention : placez raylib.dll dans v2 avant de lancer les fenetres.
if /i not "%~1"=="--auto" pause
exit /b 0

:echec
echo ECHEC : voir le message ci-dessus.
if /i not "%~1"=="--auto" pause
exit /b 1
