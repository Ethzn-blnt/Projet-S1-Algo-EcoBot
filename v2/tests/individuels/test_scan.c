#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "affichage.h"

// M4-16 : terrain fixe pour tester la fenetre sans le moteur du jeu.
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
    jeu->y_drone = CY-2;
    jeu->selection = -1;
    for (int i = 0; i < MAX_ROBOTS; i++)
    {
        jeu->robots[i].id = i+1;
        jeu->robots[i].x_robot = 3 + 6*i;
        jeu->robots[i].y_robot = 5 + 2*i;
    }
    jeu->grille[4][14] = DECHET;
    jeu->typesDechets[4][14] = TYPE_PLASTIQUE;
    jeu->grille[3][4] = DECHET;
    jeu->typesDechets[3][4] = TYPE_VERRE;
    jeu->grille[11][17] = DECHET;
    jeu->typesDechets[11][17] = TYPE_PAPIER;
    strcpy(jeu->message, "Fleches ou ZQSD : explorer     Entree : recommencer");
}

// Simulation locale du module drone pour tester uniquement l'interface.
static void scanner(Jeu *j)
{
    for (int y = j->y_drone-1; y <= j->y_drone+1; y++)
    {
        for (int x = j->x_drone-1; x <= j->x_drone+1; x++)
        {
            if (x < 0 || y < 0 || x >= COLONNES || y >= LIGNES) continue;
            j->explore[y][x] = 1;
            if (j->grille[y][x] == DECHET) j->grille[y][x] = DECHET_DETECTE;
        }
    }
}

static void jouer(Jeu *j, char touche)
{
    if (touche == '\r')
    {
        *j = (Jeu){0};
        preparer(j);
    }
    int x = j->x_drone;
    int y = j->y_drone;
    if (touche == HAUT) y--;
    if (touche == BAS) y++;
    if (touche == DROITE) x++;
    if (touche == GAUCHE) x--;
    if (x < 0 || x >= COLONNES || y < 0 || y >= LIGNES) return;
    if (j->grille[y][x] == OBSTACLE) return;
    j->x_drone = x;
    j->y_drone = y;
    scanner(j);
}

int main(void)
{
    Jeu jeu = {0};
    jouer(&jeu, '\r');
    ouvrir();
    while (1)
    {
        char touche = lireCommande();
        if (touche == 'L') break;
        if (touche) jouer(&jeu, touche);
        Jeu avant = jeu;
        afficher(&jeu, PARTIE);
        assert(memcmp(avant.explore, jeu.explore, sizeof jeu.explore) == 0);
        assert(memcmp(avant.grille, jeu.grille, sizeof jeu.grille) == 0);
        attendreImage();
    }
    fermer();
    return 0;
}
