
#include <stdio.h>
#include "affichage.h"

int main(void)
{
    char terrain[6][12] = {
        "############",
        "#....#.....#",
        "#..........#",
        "#..##......#",
        "#.....C....#",
        "############"
    };

    // 0 = aucun dechet
    // 1 = dechet non detecte
    // 2 = dechet detecte
    int etatDechets[6][12] = {0};

    // Premier dechet : inconnu
    etatDechets[2][4] = 1;

    // Deuxieme dechet : deja detecte
    etatDechets[2][7] = 2;

    printf("TEST 1 : dechet cache et dechet visible\n");

    afficherGrilleAvecDechets(
        6, 12, terrain, etatDechets,
        1, 1,   // Drone
        3, 8    // Robot
    );

    // Le drone decouvre le premier dechet
    etatDechets[2][4] = 2;

    printf("TEST 2 : nouveau dechet detecte\n");

    afficherGrilleAvecDechets(
        6, 12, terrain, etatDechets,
        1, 1,
        3, 8
    );

    // Le drone arrive sur le dechet detecte
    printf("TEST 3 : drone sur un dechet\n");

    afficherGrilleAvecDechets(
        6, 12, terrain, etatDechets,
        2, 4,
        3, 8
    );

    // Le drone repart
    printf("TEST 4 : le drone quitte la case\n");

    afficherGrilleAvecDechets(
        6, 12, terrain, etatDechets,
        1, 1,
        3, 8
    );

    return 0;
}
