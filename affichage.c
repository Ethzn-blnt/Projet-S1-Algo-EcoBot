
#include <stdio.h>
#include "affichage.h"

void afficherGrille(int lignes, int colonnes,
                    char grille[lignes][colonnes])
{
    printf("\n=== ECOBOTS - RESERVE NATURELLE ===\n\n");

    for (int i = 0; i < lignes; i++)
    {
        for (int j = 0; j < colonnes; j++)
        {
            printf("%c", grille[i][j]);
        }

        printf("\n");
    }

    printf("\n");
}
