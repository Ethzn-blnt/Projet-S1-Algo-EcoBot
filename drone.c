
#include "drone.h"

// DEPLACEMENT DU DRONE

int deplacerDrone(char grille[LIGNES][COLONNES],
                  int *x_drone, int *y_drone,
                  char commande)
{
    int nouveau_x = *x_drone;
    int nouveau_y = *y_drone;

    // Calcul de la nouvelle position
    if (commande == HAUT || commande == 'z')
    {
        nouveau_y--;
    }
    else if (commande == BAS || commande == 's')
    {
        nouveau_y++;
    }
    else if (commande == GAUCHE || commande == 'q')
    {
        nouveau_x--;
    }
    else if (commande == DROITE || commande == 'd')
    {
        nouveau_x++;
    }
    else
    {
        return DEPLACEMENT_REFUSE;
    }

    // Verification des limites de la grille
    if (nouveau_x < 0 || nouveau_x >= COLONNES ||
        nouveau_y < 0 || nouveau_y >= LIGNES)
    {
        return DEPLACEMENT_REFUSE;
    }

    // Verification des obstacles
    if (grille[nouveau_y][nouveau_x] == OBSTACLE)
    {
        return DEPLACEMENT_REFUSE;
    }

    // Mise a jour de la position
    *x_drone = nouveau_x;
    *y_drone = nouveau_y;

    return DEPLACEMENT_REUSSI;
}


// DETECTION DES DECHETS

void detecterDechets(char grille[LIGNES][COLONNES],
                     int x_drone, int y_drone)
{
    for (int i = y_drone - 1; i <= y_drone + 1; i++)
    {
        for (int j = x_drone - 1; j <= x_drone + 1; j++)
        {
            // Verification des limites de la grille
            if (i >= 0 && i < LIGNES &&
                j >= 0 && j < COLONNES)
            {
                // Detection du dechet
                if (grille[i][j] == DECHET)
                {
                    grille[i][j] = DECHET_DETECTE;
                }
            }
        }
    }
}
