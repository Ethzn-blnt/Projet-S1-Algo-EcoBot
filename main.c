
#include <stdio.h>
#include "types.h"
#include "affichage.h"
#include "drone.h"
#include "robot.h"

int main(void)
{
    // Carte provisoire en attendant simulation.c
    char grille[LIGNES][COLONNES] = {
        "############",
        "#..........#",
        "#.*...*....#",
        "#...#......#",
        "#.....C....#",
        "############"
    };

    // Position initiale du drone
    int x_drone = 1;
    int y_drone = 1;

    // Initialisation du robot
    Robot robot;
    initialiser_robot(&robot, 0, grille,
                     2, 1, 6, 4);

    // Drone selectionne au demarrage
    char enginSelectionne = SYMBOLE_DRONE;

    // Premiere detection
    detecterDechets(grille, x_drone, y_drone);

    while (1)
    {
        // Affichage de la reserve
        afficherGrilleAvecEngins(
            LIGNES, COLONNES, grille,
            y_drone, x_drone,
            robot.y_robot, robot.x_robot
        );

        afficherInformations(
            enginSelectionne,
            robot.nb_dechets,
            robot.nb_collectes
        );

        printf("\nZQSD : Deplacer l'engin\n");
        printf("R : Robot | T : Drone | L : Quitter\n");
        printf("Commande : ");
        fflush(stdout);

        char commande = lireCommande();
        printf("\n");

        // Quitter
        if (commande == TOUCHE_QUITTER)
        {
            break;
        }

        // Changer d'engin
        if (commande == TOUCHE_ROBOT)
        {
            enginSelectionne = SYMBOLE_ROBOT;
            continue;
        }

        if (commande == TOUCHE_DRONE)
        {
            enginSelectionne = SYMBOLE_DRONE;
            continue;
        }

        // Verifier si c'est une direction
        if (commande != HAUT &&
            commande != BAS &&
            commande != GAUCHE &&
            commande != DROITE)
        {
            printf("Commande inconnue.\n");
            continue;
        }

        // Deplacer le drone
        if (enginSelectionne == SYMBOLE_DRONE)
        {
            int reussi = deplacerDrone(
                grille, &x_drone, &y_drone,
                commande
            );

            if (reussi == DEPLACEMENT_REUSSI)
            {
                detecterDechets(
                    grille, x_drone, y_drone
                );
            }
            else
            {
                printf("Deplacement impossible.\n");
            }
        }
        // Deplacer le robot
        else
        {
            gerer_robot(
                &robot, grille, commande
            );
        }
    }

    printf("\nFin de la simulation EcoBots.\n");
    return 0;
}