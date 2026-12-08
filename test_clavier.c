
#include <stdio.h>
#include "affichage.h"

int main(void)
{
    char commande;

    printf("=== TEST DU CLAVIER ECOBOTS ===\n");
    printf("Z Q S D : Deplacements\n");
    printf("R : Robot\n");
    printf("T : Drone\n");
    printf("L : Quitter\n\n");

    do
    {
        printf("Appuie sur une touche : ");
        fflush(stdout);

        commande = lireCommande();

        if (commande == '\0')
        {
            printf("\nTouche speciale ignoree.\n");
        }
        else
        {
            printf("\nCommande recue : %c\n", commande);
        }

    } while (commande != 'L');

    printf("\nFin du test.\n");

    return 0;
}
