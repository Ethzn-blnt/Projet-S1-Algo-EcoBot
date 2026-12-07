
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

    // Test 1 : deux engins sur des cases differentes
    printf("TEST 1 : positions normales\n");

    afficherGrilleAvecEngins(
        6, 12, terrain,
        1, 1,   // Drone
        3, 8    // Robot
    );

    // Test 2 : le robot arrive au centre
    printf("TEST 2 : robot au centre\n");

    afficherGrilleAvecEngins(
        6, 12, terrain,
        1, 1,
        4, 6
    );

    // Test 3 : les deux engins partagent une case
    printf("TEST 3 : engins sur la meme case\n");

    afficherGrilleAvecEngins(
        6, 12, terrain,
        4, 6,
        4, 6
    );

    // Test 4 : le robot quitte le centre
    printf("TEST 4 : centre libere\n");

    afficherGrilleAvecEngins(
        6, 12, terrain,
        1, 1,
        4, 7
    );

    return 0;
}
