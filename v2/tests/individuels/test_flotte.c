#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "affichage.h"

// M4-15 : terrain fixe pour tester la fenetre sans le moteur du jeu.
static void preparer(Jeu *jeu)
{
    for (int y = 0; y < LIGNES; y++)
    {
        for (int x = 0; x < COLONNES; x++)
        {
            jeu->grille[y][x] = CASE_VIDE;
            if (x % 2 == 0 && y % 2 == 0 && (x + 3*y) % 10 < 6)
                jeu->grille[y][x] = OBSTACLE;
        }
    }
    jeu->grille[1][1] = jeu->grille[1][COLONNES-2] = STATION;
    jeu->grille[LIGNES-2][1] = jeu->grille[LIGNES-2][COLONNES-2] = STATION;
    jeu->grille[CY][CX] = CENTRE_COLLECTE;
    jeu->x_drone = CX;
    jeu->y_drone = CY-1;
    jeu->selection = 0;
    for (int i = 0; i < MAX_ROBOTS; i++)
    {
        jeu->robots[i].id = i+1;
        jeu->robots[i].x_robot = 4 + 6*i;
        jeu->robots[i].y_robot = 5 + 2*i;
    }
    jeu->grille[3][6] = DECHET_DETECTE;
    jeu->typesDechets[3][6] = TYPE_PLASTIQUE;
    jeu->grille[11][7] = DECHET_DETECTE;
    jeu->typesDechets[11][7] = TYPE_PAPIER;
    jeu->grille[5][17] = DECHET_DETECTE;
    jeu->typesDechets[5][17] = TYPE_VERRE;
    jeu->grille[6][12] = DECHET;
    jeu->typesDechets[6][12] = TYPE_PLASTIQUE;
}

// Quatre situations preparees, sans algorithme de deplacement.
static void situation(Jeu *jeu, int etape)
{
    *jeu = (Jeu){0};
    preparer(jeu);
    if (etape >= 2) jeu->grille[6][12] = DECHET_DETECTE;
    if (etape == 3)
    {
        for (int i = 0; i < MAX_ROBOTS; i++)
        {
            jeu->robots[i].x_robot = CX;
            jeu->robots[i].y_robot = CY;
        }
    }
    if (etape == 4) jeu->selection = 2;
    const char *infos[] = {
        "1/4   Plastique cache a droite du drone",
        "2/4   Plastique visible a droite du drone",
        "3/4   Trois robots au centre de collecte",
        "4/4   Centre libere, robot 3 selectionne"
    };
    snprintf(jeu->message, sizeof jeu->message, "%s      Entree : suite", infos[etape-1]);
}

int main(void)
{
    Jeu jeu;
    int etape = 1;
    situation(&jeu, etape);
    ouvrir();
    while (1)
    {
        char touche = lireCommande();
        if (touche == 'L') break;
        if (touche == '\r')
        {
            etape = etape % 4 + 1;
            situation(&jeu, etape);
        }
        Jeu avant = jeu;
        afficher(&jeu, PARTIE);
        assert(memcmp(avant.grille, jeu.grille, sizeof jeu.grille) == 0);
        assert(jeu.grille[CY][CX] == CENTRE_COLLECTE);
        attendreImage();
    }
    fermer();
    return 0;
}
