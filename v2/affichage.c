
#include <stdio.h>
#include <conio.h>
#include <ctype.h>
#include "affichage.h"
#include "types.h"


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


void afficherGrille(int lignes, int colonnes,
                    char grille[lignes][colonnes])
{
    printf("\n=== ECOBOTS - RESERVE NATURELLE ===\n\n");

    for (int i = 0; i < lignes; i++)
    {
        for (int j = 0; j < colonnes; j++)
        {
            printf("%c", grille[i][j]);
        }

        printf("\n");
    }

    printf("\n");
}
void afficherGrilleAvecEngins(
    int lignes,
    int colonnes,
    char terrain[lignes][colonnes],
    int ligneDrone,
    int colonneDrone,
    int ligneRobot,
    int colonneRobot
)
{
    printf("\n=== ECOBOTS - RESERVE NATURELLE ===\n\n");

    for (int i = 0; i < lignes; i++)
    {
        for (int j = 0; j < colonnes; j++)
        {

char symbole = terrain[i][j];

// Ne pas montrer les dechets inconnus
if (symbole == DECHET)
{
    symbole = CASE_VIDE;
}

            // Le drone et le robot sont sur la meme case
            if (i == ligneDrone && j == colonneDrone &&
                i == ligneRobot && j == colonneRobot)
            {
                symbole = 'X';
            }
            // Le drone est sur cette case
            else if (i == ligneDrone && j == colonneDrone)
            {
                symbole = 'D';
            }
            // Le robot est sur cette case
            else if (i == ligneRobot && j == colonneRobot)
            {
                symbole = 'R';
            }

            printf("%c", symbole);
        }

        printf("\n");
    }

    printf("\n");
    printf("D = Drone | R = Robot | X = Deux engins\n");
    printf("C = Centre de collecte | # = Obstacle\n\n");
}


void afficherGrilleAvecDechets(
    int lignes,
    int colonnes,
    const char terrain[lignes][colonnes],
    const int etatDechets[lignes][colonnes],
    int ligneDrone,
    int colonneDrone,
    int ligneRobot,
    int colonneRobot
)
{
    printf("\n=== ECOBOTS - RESERVE NATURELLE ===\n\n");

    for (int i = 0; i < lignes; i++)
    {
        for (int j = 0; j < colonnes; j++)
        {

char symbole = terrain[i][j];

// Masquer les dechets non detectes
if (symbole == '*')
{
    symbole = '.';
}

// Afficher les dechets detectes
if (etatDechets[i][j] == 2)
{
    symbole = '?';
}


            // Priorite aux engins sur la case
            if (i == ligneDrone && j == colonneDrone &&
                i == ligneRobot && j == colonneRobot)
            {
                symbole = 'X';
            }
            else if (i == ligneDrone && j == colonneDrone)
            {
                symbole = 'D';
            }
            else if (i == ligneRobot && j == colonneRobot)
            {
                symbole = 'R';
            }

            printf("%c", symbole);
        }

        printf("\n");
    }

    printf("\n");
    printf("D = Drone | R = Robot | X = Deux engins\n");
    printf("? = Dechet detecte | C = Centre | # = Obstacle\n\n");
}


void afficherInformations(
    char enginSelectionne,
    int chargementRobot,
    int totalDepose
)
{
    printf("\n=== ECOBOTS - INFORMATIONS ===\n\n");

    // Afficher l'engin actuellement selectionne
    if (enginSelectionne == 'D')
    {
        printf("Engin selectionne : Drone\n");
    }
    else if (enginSelectionne == 'R')
    {
        printf("Engin selectionne : Robot\n");
    }
    else
    {
        printf("Engin selectionne : Inconnu\n");
    }

    // Afficher les compteurs
    printf("Chargement robot  : %d/5\n", chargementRobot);
    printf("Total depose      : %d\n", totalDepose);
}

void afficherLegende(void)
{
    printf("\n=== LEGENDE ===\n");

    printf("# : Obstacle\n");
    printf(". : Case libre\n");
    printf("C : Centre de collecte\n");
    printf("D : Drone\n");
    printf("R : Robot\n");
    printf("X : Deux engins\n");
    printf("? : Dechet detecte\n");
    printf("\n");
}
