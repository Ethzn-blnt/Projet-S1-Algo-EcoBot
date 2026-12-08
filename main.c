
#include <stdio.h>
#include "affichage.h"

int main(void)
{
    // Au demarrage, le drone est selectionne
    char enginSelectionne = 'D';

    // 1 = programme en cours, 0 = arret
    int jeuEnCours = 1;

    printf("=== BIENVENUE DANS ECOBOTS ===\n");

    while (jeuEnCours == 1)
    {
        // Afficher l'engin selectionne
        // Les compteurs sont provisoirement a zero
        afficherInformations(enginSelectionne, 0, 0);

        printf("\nR : Selectionner le robot\n");
        printf("T : Selectionner le drone\n");
        printf("ZQSD : Deplacements (a programmer)\n");
        printf("L : Quitter\n");

        printf("\nVotre commande : ");
        fflush(stdout);

        // Lire la touche du joueur
        char commande = lireCommande();

        printf("\n");

        // Interpreter la commande
        switch (commande)
        {
            case 'R':
                enginSelectionne = 'R';
                printf("Robot selectionne !\n");
                break;

            case 'T':
                enginSelectionne = 'D';
                printf("Drone selectionne !\n");
                break;

            case 'L':
                jeuEnCours = 0;
                break;

            case 'Z':
            case 'Q':
            case 'S':
            case 'D':
                printf("Deplacement %c reconnu.\n", commande);
                printf("Le mouvement sera programme plus tard.\n");
                break;

            case '\0':
                printf("Touche speciale ignoree.\n");
                break;

            default:
                printf("Commande inconnue : ignoree.\n");
                break;
        }
    }

    printf("\nFin du programme EcoBots.\n");

    return 0;
}
