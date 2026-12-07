
#include "drone.h"

#define DECHET '?'
#define DECHET_DETECTE '!'

// DEPLACEMENT DU DRONE

int deplacerDrone(int lignes, int colonnes,
                  char terrain[lignes][colonnes],
                  int *ligneDrone, int *colonneDrone,
                  char commande)
{
    int nouvelleLigne = *ligneDrone;
    int nouvelleColonne = *colonneDrone;

    // Deplacement vers le haut
    if (commande == 'z' || commande == 'Z')
    {
        nouvelleLigne--;
    }
    // Deplacement vers le bas
    else if (commande == 's' || commande == 'S')
    {
        nouvelleLigne++;
    }
    // Deplacement vers la gauche
    else if (commande == 'q' || commande == 'Q')
    {
        nouvelleColonne--;
    }
    // Deplacement vers la droite
    else if (commande == 'd' || commande == 'D')
    {
        nouvelleColonne++;
    }
    else
    {
        return 0;
    }

    // Verification des limites de la grille
    if (nouvelleLigne < 0 || nouvelleLigne >= lignes ||
        nouvelleColonne < 0 || nouvelleColonne >= colonnes)
    {
        return 0;
    }

    // Verification des obstacles
    if (terrain[nouvelleLigne][nouvelleColonne] == '#')
    {
        return 0;
    }

    // Mise a jour de la position du drone
    *ligneDrone = nouvelleLigne;
    *colonneDrone = nouvelleColonne;

    return 1;
}


// DETECTION DES DECHETS

void detecterDechets(int lignes, int colonnes,
                     char terrain[lignes][colonnes],
                     int ligneDrone, int colonneDrone)
{
    for (int i = ligneDrone - 1; i <= ligneDrone + 1; i++)
    {
        for (int j = colonneDrone - 1; j <= colonneDrone + 1; j++)
        {
            // Verification des limites
            if (i >= 0 && i < lignes &&
                j >= 0 && j < colonnes)
            {
                // Detection d'un dechet
                if (terrain[i][j] == DECHET)
                {
                    terrain[i][j] = DECHET_DETECTE;
                }
            }
        }
    }
}
