#include <stdio.h>
#include "affichage_console.h"
#include "affichage.h"

int main(void)
{
    int compteur = 0;
    char commande;

    do
    {
        commande = lireCommande();

        if (commande == 0)
        {
            printf("Cycle %d : aucune touche\n", compteur);
        }
        else
        {
            printf("Cycle %d : touche %c\n",
                   compteur, commande);
        }

        compteur++;

        Sleep(PERIODE_MS);
    }
    while (commande != 'L');

    return 0;
}