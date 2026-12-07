#include <stdio.h>
#include "robot.h"
#include "affichage.h"

int main(void) {
    char grille[LIGNES][COLONNES] = {
        "############",
        "#..#.......#",
        "#..?.?..#..#",
        "#..?.?..#..#",
        "#..?.?..C..#",
        "############"
    };

    Robot robots[MAX_ROBOTS];
    /* Initialisation du Robot 0 en (1, 1) avec centre de collecte en (8, 4) */
    initialiser_robot(&robots[0], 0, grille, 1, 1, 8, 4);

    printf("--- ETAT INITIAL ---\n");
    afficherGrille(LIGNES, COLONNES, grille);

    /* Test 1 : Déplacement bloqué par un obstacle (droite vers '#') */
    printf("--- TEST 1 : Collision obstacle ---\n");
    gerer_robot(&robots[0], grille, 'D');

    /* Test 2 & 3 : Ramassage de 5 déchets puis blocage au 6eme (capacité max) */
    printf("--- TEST 2 & 3 : Ramassage et limite 5/5 ---\n");
    gerer_robot(&robots[0], grille, 'S'); /* (1,2) */
    gerer_robot(&robots[0], grille, 'D'); /* (2,2) -> Déchet 1 */
    gerer_robot(&robots[0], grille, 'D'); /* (3,2) -> Déchet 2 */
    gerer_robot(&robots[0], grille, 'S'); /* (3,3) -> Déchet 3 */
    gerer_robot(&robots[0], grille, 'Q'); /* (2,3) -> Déchet 4 */
    gerer_robot(&robots[0], grille, 'S'); /* (2,4) -> Déchet 5 (Plein) */
    gerer_robot(&robots[0], grille, 'D'); /* (3,4) -> 6eme déchet non ramassé */
    afficherGrille(LIGNES, COLONNES, grille);

    /* Test 4 : Retour automatique au centre et dépôt (remise à zéro) */
    printf("--- TEST 4 : Retour automatique et depot au centre ---\n");
    while (robots[0].nb_dechets > 0) {
        deplacer_robot_automatique(&robots[0], grille);
    }
    afficherGrille(LIGNES, COLONNES, grille);

    return 0;
}