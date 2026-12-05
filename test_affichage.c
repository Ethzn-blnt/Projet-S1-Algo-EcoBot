
#include "affichage.h"

int main(void)
{
    char grille[4][8] = {
        "############",
        "#..?...D...#",
        "#..##.C.R..#",
        "############"
    };

    afficherGrille(4, 8, grille);

    return 0;
}
