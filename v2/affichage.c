
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
// Les declarations Windows doivent preceder les macros CX et CY.
#include "affichage_console.h"
#include "affichage.h"
#include "simulation.h"

void ouvrir(void)
{
    clrscr();
    hide_cursor();
}

void fermer(void)
{
    set_color(LIGHTGRAY, BLACK);
    show_cursor();
    printf("\n");
}

unsigned long millisecondes(void)
{
    return GetTickCount();
}

void attendreImage(void)
{
    Sleep(16);
}

// M4-11 : lecture du clavier sans attendre une touche
char lireCommande(void)
{
    // Verifier si une touche est disponible
    if (!_kbhit())
    {
        return 0;
    }

    // Recuperer la touche
    int touche = _getch();

    // Gestion des fleches directionnelles
    if (touche == 0 || touche == 224)
    {
        switch (_getch())
        {
            case 72: return HAUT;
            case 80: return BAS;
            case 75: return GAUCHE;
            case 77: return DROITE;
            default: return 0;
        }
    }

    // Conversion en majuscule
    return (char)toupper((unsigned char)touche);
}

// M4-13 : choisir le symbole a afficher sans modifier le terrain.
static void afficherCase(const Jeu *jeu, int x, int y)
{
    char symbole = jeu->grille[y][x];
    int texte = DARKGRAY;
    int fond = BLACK;

    if (jeu->explore[y][x]) texte = LIGHTGRAY;

    // Une case avec un dechet cache ressemble a une case libre.
    if (symbole == DECHET) symbole = CASE_VIDE;

    if (symbole == CASE_VIDE && prioritaire(x, y))
    {
        symbole = '!';
        texte = LIGHTMAGENTA;
    }
    else if (symbole == OBSTACLE) texte = LIGHTGREEN;
    else if (symbole == CENTRE_COLLECTE || symbole == STATION) texte = YELLOW;
    else if (symbole == DECHET_DETECTE)
    {
        texte = WHITE;
        switch (jeu->typesDechets[y][x])
        {
            case TYPE_PLASTIQUE: symbole = 'B'; break;
            case TYPE_PAPIER:    symbole = 'P'; break;
            case TYPE_VERRE:     symbole = 'V'; break;
            default:             symbole = '?'; break;
        }
    }

    // Le carre bleu indique le scan du drone, y compris les diagonales.
    if (abs(x - jeu->x_drone) <= 1 && abs(y - jeu->y_drone) <= 1)
        fond = BLUE;

    // Les robots sont superposes au terrain uniquement a l'ecran.
    int nbRobots = 0;
    for (int i = 0; i < MAX_ROBOTS; i++)
    {
        if (jeu->robots[i].x_robot == x && jeu->robots[i].y_robot == y)
        {
            nbRobots++;
            symbole = '1' + i;
            texte = LIGHTRED;
            if (jeu->selection == i)
            {
                texte = BLACK;
                fond = YELLOW;
            }
        }
    }

    // Plusieurs robots peuvent stationner au centre.
    if (nbRobots > 1) symbole = CENTRE_COLLECTE;

    if (jeu->x_drone == x && jeu->y_drone == y)
    {
        if (nbRobots > 0) symbole = 'X';
        else symbole = 'D';
        texte = LIGHTCYAN;
        fond = BLUE;
    }

    set_color(texte, fond);
    printf(" %c ", symbole);
    fflush(stdout);
}

static void afficherGrilleAvecEngins(const Jeu *jeu)
{
    for (int y = 0; y < LIGNES; y++)
    {
        for (int x = 0; x < COLONNES; x++)
        {
            afficherCase(jeu, x, y);
        }
        set_color(LIGHTGRAY, BLACK);
        printf("\n");
    }
}

static void afficherEnergie(int batterie)
{
    if (batterie <= 20) text_color(LIGHTRED);
    else if (batterie <= 50) text_color(YELLOW);
    else text_color(LIGHTGREEN);
    printf("%3d%%", batterie);
    fflush(stdout);
    text_color(LIGHTGRAY);
}

static void afficherInformations(const Jeu *jeu)
{
    char marque = ' ';
    if (jeu->selection == -1) marque = '>';
    printf(" %cDrone ", marque);
    afficherEnergie(jeu->batterieDrone);

    int auCentre = 0;
    for (int i = 0; i < MAX_ROBOTS; i++)
    {
        const Robot *r = &jeu->robots[i];
        if (r->x_robot == CX && r->y_robot == CY) auCentre++;
        marque = ' ';
        if (jeu->selection == i) marque = '>';
        printf("   %cR%d ", marque, i+1);
        afficherEnergie(r->batterie);
        printf(" %d/%d", r->nb_dechets, CAPACITE_MAX);
    }

    printf("\n Au centre : %d/%d   Detectes : B plastique %3d  P papier %3d  V verre %3d\n",
           auCentre, MAX_ROBOTS,
           jeu->statistiques.detectesParType[TYPE_PLASTIQUE],
           jeu->statistiques.detectesParType[TYPE_PAPIER],
           jeu->statistiques.detectesParType[TYPE_VERRE]);
}

void afficher(const Jeu *jeu, Ecran ecran)
{
    const char *titre = "MANUEL";
    const char *message = jeu->message;
    if (jeu->mode == MODE_AUTOMATIQUE) titre = "AUTOMATIQUE";

    if (ecran == MENU)
    {
        titre = "MENU";
        message = "M ou A pour commencer. Le drone reste manuel.";
    }
    else if (ecran == PAUSE)
    {
        titre = "PAUSE";
        message = "P pour reprendre.";
    }
    else if (ecran == VICTOIRE)
    {
        titre = "MISSION ACCOMPLIE";
        message = "Bravo ! M ou A pour rejouer.";
    }

    // Reecrire au meme endroit pour garder une grille fixe.
    gotoxy(0, 0);
    set_color(LIGHTCYAN, BLACK);
    printf(" ECOBOTS   %-18s  %2d/%d livres   %5d pts   %5d pas\n",
           titre, jeu->statistiques.totalDeposes, OBJECTIF, jeu->score, jeu->mouvements);
    fflush(stdout);
    set_color(LIGHTGRAY, BLACK);
    afficherGrilleAvecEngins(jeu);
    afficherInformations(jeu);
    puts(" # arbre   + station   C centre   ! zone prioritaire   X drone + robot");
    puts(" M manuel | A automatique | T drone | R ou 1-3 robots | ZQSD ou fleches");
    puts(" P pause/reprise | B secours a 0% | L quitter | > engin selectionne");
    printf(" %-74.74s\n", message);
    fflush(stdout);
}
