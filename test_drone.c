
#include <stdio.h>
#include "types.h"
#include "drone.h"

int main(void)
{
    char grille[LIGNES][COLONNES];
    int x_drone = 2;
    int y_drone = 2;
    int resultat;

    // Initialisation de la grille
    for (int i = 0; i < LIGNES; i++)
    {
        for (int j = 0; j < COLONNES; j++)
        {
            grille[i][j] = CASE_VIDE;
        }
    }

    // TEST 1 : Deplacement autorise
    resultat = deplacerDrone(grille, &x_drone, &y_drone, DROITE);

    printf("TEST 1 : Deplacement autorise\n");
    printf("Resultat : %d\n", resultat);
    printf("Position : (%d, %d)\n\n", x_drone, y_drone);

    // TEST 2 : Deplacement vers un obstacle
    grille[2][4] = OBSTACLE;

    resultat = deplacerDrone(grille, &x_drone, &y_drone, DROITE);

    printf("TEST 2 : Obstacle\n");
    printf("Resultat : %d\n", resultat);
    printf("Position : (%d, %d)\n\n", x_drone, y_drone);

    // TEST 3 : Sortie de la grille
    x_drone = 0;
    y_drone = 0;

    resultat = deplacerDrone(grille, &x_drone, &y_drone, GAUCHE);

    printf("TEST 3 : Sortie de la grille\n");
    printf("Resultat : %d\n", resultat);
    printf("Position : (%d, %d)\n\n", x_drone, y_drone);

    // TEST 4 : Detection des dechets
    x_drone = 5;
    y_drone = 3;

    grille[2][4] = DECHET;
    grille[3][5] = DECHET;
    grille[4][6] = DECHET;
    grille[0][0] = DECHET;

    detecterDechets(grille, x_drone, y_drone);

    printf("TEST 4 : Detection des dechets\n");
    printf("Dechet proche 1 : %c\n", grille[2][4]);
    printf("Dechet proche 2 : %c\n", grille[3][5]);
    printf("Dechet proche 3 : %c\n", grille[4][6]);
    printf("Dechet eloigne : %c\n\n", grille[0][0]);

    // TEST 5 : Memorisation des dechets
    x_drone = 10;
    y_drone = 0;

    detecterDechets(grille, x_drone, y_drone);

    printf("TEST 5 : Memorisation\n");
    printf("Ancien dechet detecte : %c\n", grille[3][5]);

    
// TEST 6 : Les quatre directions
    x_drone = 8;
    y_drone = 3;

    printf("\nTEST 6 : Les quatre directions\n");

    deplacerDrone(grille, &x_drone, &y_drone, HAUT);
    printf("Haut : (%d, %d)\n", x_drone, y_drone);

    deplacerDrone(grille, &x_drone, &y_drone, BAS);
    printf("Bas : (%d, %d)\n", x_drone, y_drone);

    deplacerDrone(grille, &x_drone, &y_drone, GAUCHE);
    printf("Gauche : (%d, %d)\n", x_drone, y_drone);

    deplacerDrone(grille, &x_drone, &y_drone, DROITE);
    printf("Droite : (%d, %d)\n", x_drone, y_drone);


// TEST 7 : Commande invalide
resultat = deplacerDrone(grille, &x_drone, &y_drone, 'P');

    printf("\nTEST 7 : Commande invalide\n");
    printf("Resultat : %d\n", resultat);
    printf("Position : (%d, %d)\n", x_drone, y_drone);


// TEST 8 : Detection dans un coin
    x_drone = 0;
    y_drone = 0;

    grille[0][0] = DECHET;
    grille[0][1] = DECHET;
    grille[1][0] = DECHET;
    grille[1][1] = DECHET;
    grille[2][2] = DECHET;

    detecterDechets(grille, x_drone, y_drone);

    printf("\nTEST 8 : Detection dans un coin\n");
    printf("Case (0,0) : %c\n", grille[0][0]);
    printf("Case (1,0) : %c\n", grille[0][1]);
    printf("Case (0,1) : %c\n", grille[1][0]);
    printf("Case (1,1) : %c\n", grille[1][1]);
    printf("Case (2,2) : %c\n", grille[2][2]);


// TEST 9 : Commande en minuscule
    x_drone = 8;
    y_drone = 3;

    resultat = deplacerDrone(grille, &x_drone, &y_drone, 'z');

    printf("\nTEST 9 : Commande en minuscule\n");
    printf("Resultat : %d\n", resultat);
    printf("Position : (%d, %d)\n", x_drone, y_drone);

    return 0;
}
