
#include <stdio.h>
#include "affichage.h"

int main(void)
{
    // Test 1 : le drone est selectionne
    printf("TEST 1 : Drone selectionne\n");

    afficherInformations('D', 0, 0);
    afficherLegende();

    // Test 2 : le robot est selectionne
    printf("TEST 2 : Robot selectionne\n");

    afficherInformations('R', 3, 7);
    afficherLegende();

    // Test 3 : le robot est plein
    printf("TEST 3 : Robot plein\n");

    afficherInformations('R', 5, 12);
    afficherLegende();

    return 0;
}
