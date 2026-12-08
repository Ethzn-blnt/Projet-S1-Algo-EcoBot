
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "types.h"
#include "drone.h"
#include "affichage.h"

int main(void)
{
    char grille[LIGNES][COLONNES];
    char grille_visible[LIGNES][COLONNES];

    int x_drone = 2;
    int y_drone = 2;

    int x_robot = 0;
    int y_robot = 5;

    int resultat = DEPLACEMENT_REUSSI;
    char commande;

    // Initialisation de la grille
    for (int i = 0; i < LIGNES; i++)
    {
        for (int j = 0; j < COLONNES; j++)
        {
            grille[i][j] = CASE_VIDE;
        }
    }

    // Placement des obstacles
    grille[2][3] = OBSTACLE;
    grille[3][3] = OBSTACLE;
    grille[4][8] = OBSTACLE;

    // Placement des dechets
    grille[1][4] = DECHET;
    grille[3][6] = DECHET;
    grille[4][9] = DECHET;
    grille[0][10] = DECHET;

    // Placement du centre de collecte
    grille[5][1] = CENTRE_COLLECTE;

    // Detection initiale
    detecterDechets(grille, x_drone, y_drone);

    // Boucle principale du test
    while (1)
    {
        system("cls");

        // Masquage des dechets non detectes
        for (int i = 0; i < LIGNES; i++)
        {
            for (int j = 0; j < COLONNES; j++)
            {
                if (grille[i][j] == DECHET)
                {
                    grille_visible[i][j] = CASE_VIDE;
                }
                else
                {
                    grille_visible[i][j] = grille[i][j];
                }
            }
        }

        // Affichage de la grille
        afficherGrilleAvecEngins(
            LIGNES, COLONNES, grille_visible,
            y_drone, x_drone,
            y_robot, x_robot
        );

        printf("\nPosition du drone : (%d, %d)\n",
               x_drone, y_drone);

        if (resultat == DEPLACEMENT_REFUSE)
        {
            printf("Deplacement impossible !\n");
        }

        printf("\nZ : Haut");
        printf("\nS : Bas");
        printf("\nQ : Gauche");
        printf("\nD : Droite");
        printf("\nX : Quitter\n");

        commande = _getch();

        if (commande == 'x' || commande == 'X')
        {
            break;
        }

        resultat = deplacerDrone(
            grille, &x_drone, &y_drone, commande
        );

        if (resultat == DEPLACEMENT_REUSSI)
        {
            detecterDechets(grille, x_drone, y_drone);
        }
    }

    return 0;
}
