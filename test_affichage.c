
#include "affichage.h"

int main(void)
{
    char grille[4][8] = {
        "########",
        "#..?...#",
        "#..R.C.#",
        "########"
    };

    afficherGrille(4, 8, grille);

    return 0;
}
