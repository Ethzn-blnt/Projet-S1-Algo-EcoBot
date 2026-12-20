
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

int detecterDechets(Jeu *jeu)
{
    int nouveaux_detectes = 0;

    for (int i = jeu->y_drone - 1; i <= jeu->y_drone + 1; i++)
    {
        for (int j = jeu->x_drone - 1; j <= jeu->x_drone + 1; j++)
        {
            // Verification des limites
            if (i >= 0 && i < LIGNES &&
                j >= 0 && j < COLONNES)
            {
                // Memorisation de la case exploree
                jeu->explore[i][j] = 1;

                // Detection du dechet
                if (jeu->grille[i][j] == DECHET)
                {
                    jeu->grille[i][j] = DECHET_DETECTE;
                    nouveaux_detectes++;

                    // Statistiques par type de dechet
                    t_type_dechet type = jeu->typesDechets[i][j];

                    if (type > TYPE_AUCUN && type < NB_TYPES_DECHETS)
                    {
                        jeu->statistiques.detectesParType[type]++;
                    }
                }
            }
        }
    }

    // Mise a jour des statistiques globales
    jeu->statistiques.totalDetectes += nouveaux_detectes;

    return nouveaux_detectes;
}