#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "affichage.h"

// M4-17 : terrain fixe pour tester la fenetre sans le moteur du jeu.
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
    jeu->x_drone = 13;
    jeu->y_drone = 5;
    jeu->batterieDrone = 76;
    for (int y = 3; y <= 9; y++)
        for (int x = 5; x <= 16; x++)
            jeu->explore[y][x] = 1;

    for (int i = 0; i < MAX_ROBOTS; i++)
    {
        Robot *r = &jeu->robots[i];
        r->id = i+1;
        r->capacite_max = CAPACITE_MAX;
        r->nb_collectes = 2;
    }
    jeu->robots[0].x_robot = 9;
    jeu->robots[0].y_robot = 7;
    jeu->robots[0].batterie = 21;
    jeu->robots[0].nb_dechets = 4;
    jeu->robots[0].pointsSac = 60;
    jeu->robots[1].x_robot = 6;
    jeu->robots[1].y_robot = 5;
    jeu->robots[1].batterie = 50;
    jeu->robots[1].nb_dechets = 2;
    jeu->robots[1].pointsSac = 30;
    jeu->robots[2].x_robot = 15;
    jeu->robots[2].y_robot = 9;
    jeu->robots[2].batterie = 85;
    jeu->selection = 0;
    jeu->grille[7][10] = DECHET_DETECTE;
    jeu->typesDechets[7][10] = TYPE_PLASTIQUE;
    jeu->grille[3][7] = DECHET_DETECTE;
    jeu->typesDechets[3][7] = TYPE_VERRE;
    jeu->grille[8][13] = DECHET_DETECTE;
    jeu->typesDechets[8][13] = TYPE_PAPIER;
    jeu->statistiques.totalApparus = 15;
    jeu->statistiques.totalDetectes = 15;
    jeu->statistiques.totalRamasses = 12;
    jeu->statistiques.totalDeposes = 6;
    jeu->score = 90;
}

// Ces instantanes simulent les donnees que le moteur enverra a l'affichage.
static void situation(Jeu *j, int etape)
{
    *j = (Jeu){0};
    preparer(j);
    Robot *r = &j->robots[0];
    if (etape >= 2)
    {
        r->x_robot = 10;
        r->batterie = 20;
        r->nb_dechets = 5;
        r->pointsSac = 70;
        j->grille[7][10] = CASE_VIDE;
        j->typesDechets[7][10] = TYPE_AUCUN;
        j->statistiques.totalRamasses = 13;
    }
    if (etape >= 3)
    {
        r->x_robot = CX;
        r->y_robot = CY;
        r->batterie = ENERGIE;
        r->nb_dechets = 0;
        r->nb_collectes = 7;
        r->pointsSac = 0;
        j->statistiques.totalDeposes = 11;
        j->score = 160;
    }
    if (etape >= 4)
    {
        j->selection = -1;
        j->batterieDrone = 0;
    }
    if (etape == 5)
    {
        j->batterieDrone = 40;
        j->score = 135;
    }
    const char *messages[] = {
        "R1 approche du plastique avec 4 dechets.",
        "R1 plein. Batterie faible. Retour au centre.",
        "R1 a depose 5 dechets. Gain de 70 points.",
        "Drone a plat. Secours necessaire.",
        "Secours du drone : +40 energie, -25 points."
    };
    snprintf(j->message,sizeof j->message,"%d/5   %s    Entree : suite", etape,messages[etape-1]);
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
            etape = etape % 5 + 1;
            situation(&jeu, etape);
        }
        // L'affichage ne doit modifier ni les sacs, ni le score, ni la carte.
        Jeu avant;
        memcpy(&avant, &jeu, sizeof jeu);
        afficher(&jeu, PARTIE);
        assert(memcmp(&avant, &jeu, sizeof jeu) == 0);
        attendreImage();
    }
    fermer();
    return 0;
}