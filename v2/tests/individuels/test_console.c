#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "affichage.h"
#include "simulation.h"

// Ce fichier teste uniquement l'affichage. Ne pas le compiler avec main.c
// ou simulation.c. Les positions et les compteurs sont des donnees d'essai.
int prioritaire(int x, int y)
{
    return (x >= 2 && x <= 5 && y >= 2 && y <= 4) ||
           (x >= 16 && x <= 19 && y >= 9 && y <= 11);
}

static void preparer(Jeu *j)
{
    *j = (Jeu){0};
    for (int y = 0; y < LIGNES; y++)
    {
        for (int x = 0; x < COLONNES; x++)
        {
            j->grille[y][x] = CASE_VIDE;
            if (y < 8) j->explore[y][x] = 1;
            if (y % 3 == 0 && x % 4 == 0) j->grille[y][x] = OBSTACLE;
        }
    }

    j->grille[CY][CX] = CENTRE_COLLECTE;
    j->grille[1][1] = j->grille[1][20] = STATION;
    j->grille[12][1] = j->grille[12][20] = STATION;
    j->x_drone = 8;
    j->y_drone = 5;
    j->batterieDrone = 92;
    j->selection = 0;
    for (int i = 0; i < MAX_ROBOTS; i++)
    {
        j->robots[i].id = i+1;
        j->robots[i].x_robot = 4 + 5*i;
        j->robots[i].y_robot = 7;
        j->robots[i].capacite_max = CAPACITE_MAX;
        j->robots[i].nb_dechets = i;
        j->robots[i].batterie = 85 - 35*i;
    }

    // L'objet en (9,5) sera revele au deuxieme ecran.
    j->grille[5][9] = DECHET;
    j->typesDechets[5][9] = TYPE_PLASTIQUE;
    j->grille[4][7] = DECHET_DETECTE;
    j->typesDechets[4][7] = TYPE_PAPIER;
    j->grille[6][9] = DECHET_DETECTE;
    j->typesDechets[6][9] = TYPE_VERRE;
    j->statistiques.detectesParType[TYPE_PAPIER] = 2;
    j->statistiques.detectesParType[TYPE_VERRE] = 3;
    j->statistiques.totalDetectes = 5;
    j->statistiques.totalApparus = 6;
}

// Chaque ecran simule un etat precis, sans deplacement autonome.
static void choisirEcran(Jeu *j, int etape)
{
    if (etape == 1)
        strcpy(j->message, "1/4  Objet cache a droite du drone. Entree : suite | L : fin");
    if (etape == 2)
    {
        j->grille[5][9] = DECHET_DETECTE;
        j->statistiques.detectesParType[TYPE_PLASTIQUE]++;
        j->statistiques.totalDetectes++;
        strcpy(j->message, "2/4  Le plastique B devient visible. Entree : suite | L : fin");
    }
    if (etape == 3)
    {
        j->robots[0].x_robot = CX;
        j->robots[0].y_robot = CY;
        j->x_drone = CX;
        j->y_drone = CY;
        strcpy(j->message, "3/4  Drone et R1 sur le centre : X. Entree : suite | L : fin");
    }
    if (etape == 4)
    {
        j->x_drone = 8;
        j->y_drone = 5;
        j->robots[0].x_robot = CX+1;
        j->mode = MODE_AUTOMATIQUE;
        j->selection = -1;
        strcpy(j->message, "4/4  Le centre C reapparait. Entree ou L : fin");
    }
}

int main(int argc, char **argv)
{
    Jeu j;
    int autoTest = argc == 2 && strcmp(argv[1], "--auto") == 0;
    preparer(&j);
    ouvrir();

    for (int etape = 1; etape <= 4; etape++)
    {
        choisirEcran(&j, etape);
        Jeu avant = j;
        afficher(&j, PARTIE);
        assert(memcmp(avant.grille, j.grille, sizeof j.grille) == 0);
        assert(j.grille[CY][CX] == CENTRE_COLLECTE);
        if (!autoTest)
        {
            char touche = 0;
            while (touche != '\r' && touche != 'L')
            {
                touche = lireCommande();
                attendreImage();
            }
            if (touche == 'L')
            {
                fermer();
                return 0;
            }
        }
    }
    fermer();
    puts("OK : 4 affichages, grille conservee et centre intact.");
    return 0;
}