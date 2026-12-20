#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "simulation.h"
#include "drone.h"
#include "robot.h"

/* ------------------------------------------------------------------
   prioritaire : dit si la case (x, y) est dans une zone prioritaire.
   Deux zones rectangulaires. Retourne 1 si oui, 0 sinon.
   ------------------------------------------------------------------ */
int prioritaire(int x, int y)
{
    return (x >= 2 && x <= 5 && y >= 2 && y <= 4) ||
           (x >= 16 && x <= 19 && y >= 9 && y <= 11);
}

/* ------------------------------------------------------------------
   placer : pose un dechet de type "type" sur la case (x, y)
   et compte une apparition de plus dans les statistiques.
   (static = fonction utilisable seulement dans ce fichier)
   ------------------------------------------------------------------ */
static void placer(Jeu *j, int x, int y, t_type_dechet type)
{
    j->grille[y][x] = DECHET;
    j->typesDechets[y][x] = type;
    j->statistiques.totalApparus++;
}

/* ------------------------------------------------------------------
   genererDechet : fait apparaitre UN dechet sur une case libre.
   Retourne 1 si un dechet a ete place, 0 s'il n'y a aucune place.
   Methode des "tickets" : chaque case libre a 1 ticket, et une case
   prioritaire en a 2 (donc 2 fois plus de chances d'etre tiree).
   ------------------------------------------------------------------ */
int genererDechet(Jeu *j)
{
    // La liste est finie meme si la carte est pleine : pas de boucle infinie.
    int tickets[2 * LIGNES * COLONNES];
    int n = 0;
    for (int y = 0; y < LIGNES; y++) {
        for (int x = 0; x < COLONNES; x++) {
            if (j->grille[y][x] != CASE_VIDE) continue;       // obstacle, centre, station, dechet
            if (j->x_drone == x && j->y_drone == y) continue; // le drone est la
            if (!verifier_deplacement(j, x, y)) continue;     // un robot est la
            tickets[n++] = y * COLONNES + x;
            if (prioritaire(x, y)) tickets[n++] = y * COLONNES + x; // 2e ticket
        }
    }
    if (n == 0) return 0;                       // aucun emplacement disponible
    int caseTiree = tickets[rand() % n];        // on tire un ticket au hasard
    placer(j, caseTiree % COLONNES, caseTiree / COLONNES, 1 + rand() % 3);
    return 1;
}

/* ------------------------------------------------------------------
   initialiserJeu : prepare une partie complete.
   ------------------------------------------------------------------ */
void initialiserJeu(Jeu *j)
{
    *j = (Jeu){0};   // tout remettre a zero

    // Obstacles : seulement sur les cases ou x ET y sont pairs.
    // Les lignes et colonnes impaires restent donc toujours libres :
    // chaque case libre rejoint le reseau de passages.
    for (int y = 0; y < LIGNES; y++) {
        for (int x = 0; x < COLONNES; x++) {
            j->grille[y][x] = CASE_VIDE;
            if (x % 2 == 0 && y % 2 == 0 && rand() % 100 < 53)
                j->grille[y][x] = OBSTACLE;
        }
    }

    // Centre de collecte et les 4 stations de recharge (aux 4 coins)
    j->grille[CY][CX] = CENTRE_COLLECTE;
    j->grille[1][1] = j->grille[12][20] = STATION;
    j->grille[1][20] = j->grille[12][1] = STATION;

    // Drone : position de depart, case rendue libre, batterie pleine
    j->x_drone = CX;
    j->y_drone = 6;
    j->grille[6][CX] = CASE_VIDE;
    j->selection = -1;              // -1 = le drone est selectionne
    j->batterieDrone = ENERGIE;

    // Les robots partent du centre
    for (int i = 0; i < MAX_ROBOTS; i++)
        initialiser_robot(&j->robots[i], i + 1, CX, CY);

    // 3 dechets places a la main dans le premier scan (pour essayer A tout de suite)
    placer(j, 10, 7, TYPE_PLASTIQUE);
    placer(j, 11, 5, TYPE_PAPIER);
    placer(j, 12, 7, TYPE_VERRE);

    // 36 dechets au hasard : 3 + 36 = 39 objets
    for (int i = 0; i < 36; i++) genererDechet(j);

    detecterDechets(j);   // premier scan (fonction d'Ambroise)
    snprintf(j->message, sizeof j->message, "Explore avec le drone. A lance la flotte.");
}

/* ------------------------------------------------------------------
   apresDeplacement : appelee apres chaque deplacement reussi.
   Une fois sur trois en moyenne, un nouveau dechet apparait.
   ------------------------------------------------------------------ */
void apresDeplacement(Jeu *j)
{
    j->mouvements++;
    if (rand() % PROBA_APPARITION == 0) genererDechet(j);
}

/* ------------------------------------------------------------------
   gagne : 1 si les livraisons cumulees atteignent l'objectif (15).
   ------------------------------------------------------------------ */
int gagne(const Jeu *j)
{
    return j->statistiques.totalDeposes >= OBJECTIF;
}

/* ------------------------------------------------------------------
   piloterDrone : un pas du drone. Retourne 1 si le drone a bouge.
   ------------------------------------------------------------------ */
static int piloterDrone(Jeu *j, char touche)
{
    if (!j->batterieDrone) {                       // batterie vide : pas de pas
        snprintf(j->message, sizeof j->message, "Drone vide. B pour le secours.");
        return 0;
    }
    if (!deplacerDrone(j->grille, &j->x_drone, &j->y_drone, touche)) {
        snprintf(j->message, sizeof j->message, "Drone bloque par un arbre ou la limite.");
        return 0;
    }
    j->batterieDrone--;                            // 1 unite par pas valide
    int recharge = j->grille[j->y_drone][j->x_drone] == STATION;
    if (recharge) j->batterieDrone = ENERGIE;      // station : batterie pleine
    apresDeplacement(j);                           // compteur + apparition eventuelle
    int n = detecterDechets(j);                    // scan (fonction d'Ambroise)

    // Un robot peut deja etre sur un dechet qui vient d'etre revele
    int pris = 0;
    for (int i = 0; i < MAX_ROBOTS; i++) pris += ramasser_dechet(j, &j->robots[i]);

    snprintf(j->message, sizeof j->message, "%sScan : %d nouveau(x), %d pris sur place.",
             recharge ? "Recharge. " : "", n, pris);
    return 1;
}

/* ------------------------------------------------------------------
   traiterCommande : reagit a une touche du clavier.
   Retourne 1 si un engin a bouge, 0 sinon.
   ------------------------------------------------------------------ */
int traiterCommande(Jeu *j, char touche)
{
    if (gagne(j)) return 0;                        // partie finie : on ignore tout
    char c = (char)toupper((unsigned char)touche); // minuscule ou majuscule
    char *m = j->message;
    size_t taille = sizeof j->message;

    if (c == 'T' || c == 'A' || c == 'M') {
        // A = flotte automatique, M = manuel, T = reprendre le drone
        if (c == 'A') j->mode = MODE_AUTOMATIQUE;
        if (c == 'M') j->mode = MODE_MANUEL;
        if (c != 'M') j->selection = -1;           // le drone reste manuel
        snprintf(m, taille, "%s", j->mode ? "Flotte autonome. Le drone reste manuel." :
                 "Mode manuel. T drone, R ou 1-3 robots.");
    } else if (c == 'R' || (c >= '1' && c <= '3')) {
        // Selectionner un robot remet le mode manuel
        j->mode = MODE_MANUEL;
        j->selection = c == 'R' ? (j->selection + 1) % MAX_ROBOTS : c - '1';
        snprintf(m, taille, "R%d en manuel. A relance la flotte.", j->selection + 1);
    } else if (c == 'B') {
        // Secours : seulement si la batterie est a 0 (cout : -25 points)
        int *b = j->selection < 0 ? &j->batterieDrone : &j->robots[j->selection].batterie;
        if (*b == 0) {
            *b = 40;
            j->score -= 25;
            snprintf(m, taille, "Secours sur place : +40 energie, -25 pts.");
        } else snprintf(m, taille, "Secours reserve aux batteries vides.");
    } else if (c == HAUT || c == BAS || c == GAUCHE || c == DROITE) {
        // Deplacement : drone si selection < 0, sinon le robot selectionne
        if (j->selection < 0) return piloterDrone(j, c);
        return gerer_robot(j, j->selection, c);
    }
    return 0;
}

/* ------------------------------------------------------------------
   cycleAutomatique : un tour de la flotte (code de Mathieu) si le
   mode automatique est actif et que la partie n'est pas gagnee.
   ------------------------------------------------------------------ */
void cycleAutomatique(Jeu *j)
{
    if (j->mode == MODE_AUTOMATIQUE && !gagne(j))
        gerer_flotte_automatique(j);
}