// Pour les tests graphiques seuls. En jeu, simulation.c fournit cette fonction.
#include "simulation.h"

int prioritaire(int x, int y)
{
    return (x >= 2 && x <= 5 && y >= 2 && y <= 4) ||
           (x >= 16 && x <= 19 && y >= 9 && y <= 11);
}