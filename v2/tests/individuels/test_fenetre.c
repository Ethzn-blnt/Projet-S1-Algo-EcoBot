#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "affichage.h"

// M4-14 : terrain fixe pour tester la fenetre sans le moteur du jeu.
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
    strcpy(jeu->message, "Fleches ou ZQSD   Deplacer le drone       Entree   Revenir au depart");
}

// Ce deplacement sert seulement au test. Le drone survole les arbres.
static void deplacer(Jeu *jeu, char touche)
{
    if (touche == HAUT && jeu->y_drone > 0) jeu->y_drone--;
    if (touche == BAS && jeu->y_drone < LIGNES-1) jeu->y_drone++;
    if (touche == GAUCHE && jeu->x_drone > 0) jeu->x_drone--;
    if (touche == DROITE && jeu->x_drone < COLONNES-1) jeu->x_drone++;
    if (touche == '\r')
    {
        jeu->x_drone = CX;
        jeu->y_drone = CY-1;
    }
}

int main(void)
{
    Jeu jeu = {0};
    preparer(&jeu);
    Jeu depart = jeu;
    ouvrir();
    while (1)
    {
        char touche = lireCommande();
        if (touche == 'L') break;
        deplacer(&jeu, touche);
        afficher(&jeu, PARTIE);
        assert(memcmp(depart.grille, jeu.grille, sizeof jeu.grille) == 0);
        attendreImage();
    }
    fermer();
    puts("OK : fenetre fermee, grille intacte.");
    return 0;
}