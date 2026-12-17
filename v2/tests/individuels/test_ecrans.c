#include <stdio.h>
#include "simulation.h"

// M4-18 : ce fichier remplace le moteur pour tester le vrai main.c.
// La partie commence a un depot de la victoire. R1 est a 5 pas du centre.
void initialiserJeu(Jeu *j)
{
    *j = (Jeu){0};
    for (int y = 0; y < LIGNES; y++)
    {
        for (int x = 0; x < COLONNES; x++)
        {
            j->grille[y][x] = CASE_VIDE;
            if (x%2 == 0 && y%2 == 0 && (x+3*y)%10 < 6)
                j->grille[y][x] = OBSTACLE;
            if (y >= 4 && y <= 9) j->explore[y][x] = 1;
        }
    }
    j->grille[CY][CX] = CENTRE_COLLECTE;
    j->grille[1][1] = j->grille[1][COLONNES-2] = STATION;
    j->grille[LIGNES-2][1] = j->grille[LIGNES-2][COLONNES-2] = STATION;
    j->x_drone = 13;
    j->y_drone = 5;
    j->batterieDrone = 76;
    for (int i = 0; i < MAX_ROBOTS; i++)
    {
        Robot *r = &j->robots[i];
        r->id = i+1;
        r->capacite_max = CAPACITE_MAX;
        r->x_robot = CX;
        r->y_robot = CY;
        r->batterie = ENERGIE;
        r->nb_collectes = 5;
    }
    Robot *r = &j->robots[0];
    r->x_robot = CX-5;
    r->nb_collectes = 4;
    r->nb_dechets = 1;
    r->pointsSac = 15;
    r->batterie = 46;
    j->statistiques.totalApparus = OBJECTIF;
    j->statistiques.totalDetectes = OBJECTIF;
    j->statistiques.totalRamasses = OBJECTIF;
    j->statistiques.totalDeposes = OBJECTIF-1;
    j->score = 210;
    j->mouvements = 95;
}

int gagne(const Jeu *j)
{
    return j->statistiques.totalDeposes >= OBJECTIF;
}

static void avancer(Jeu *j)
{
    Robot *r = &j->robots[0];
    if (gagne(j)) return;
    r->x_robot++;
    r->batterie--;
    j->mouvements++;
    if (r->x_robot == CX)
    {
        j->statistiques.totalDeposes += r->nb_dechets;
        r->nb_collectes += r->nb_dechets;
        j->score += r->pointsSac;
        r->nb_dechets = 0;
        r->pointsSac = 0;
        r->batterie = ENERGIE;
    }
}

int traiterCommande(Jeu *j, char touche)
{
    if (touche == 'A')
    {
        j->mode = MODE_AUTOMATIQUE;
        j->selection = -1;
        snprintf(j->message, sizeof j->message, "Essai : retour automatique de R1 au centre.");
    }
    else if (touche == 'M')
    {
        j->mode = MODE_MANUEL;
        j->selection = 0;
        snprintf(j->message, sizeof j->message, "Essai : fleche droite pour avancer R1. P pour la pause.");
    }
    else if (touche == DROITE && j->mode == MODE_MANUEL)
    {
        avancer(j);
        return 1;
    }
    return 0;
}

void cycleAutomatique(Jeu *j)
{
    avancer(j);
}
