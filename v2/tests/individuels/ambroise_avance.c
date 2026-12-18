#include <stdio.h>
#include <assert.h>
#include "drone.h"

int main(void)
{
    Jeu jeu = {0};

    // TEST 1 : Deplacements haut et gauche
    jeu.x_drone = 5;
    jeu.y_drone = 5;

    assert(deplacerDrone(jeu.grille, &jeu.x_drone,
                         &jeu.y_drone, HAUT) == 1);

    assert(deplacerDrone(jeu.grille, &jeu.x_drone,
                         &jeu.y_drone, GAUCHE) == 1);

    assert(jeu.x_drone == 4 && jeu.y_drone == 4);

    printf("TEST 1 : Deplacements haut et gauche OK\n");

    // TEST 2 : Limite gauche
    jeu.x_drone = 0;

    assert(deplacerDrone(jeu.grille, &jeu.x_drone,
                         &jeu.y_drone, GAUCHE) == 0);

    printf("TEST 2 : Limite gauche OK\n");

    // TEST 3 : Limites droite et basse
    jeu.x_drone = COLONNES - 1;
    jeu.y_drone = LIGNES - 1;

    assert(deplacerDrone(jeu.grille, &jeu.x_drone,
                         &jeu.y_drone, DROITE) == 0);

    assert(deplacerDrone(jeu.grille, &jeu.x_drone,
                         &jeu.y_drone, BAS) == 0);

    printf("TEST 3 : Limites droite et basse OK\n");

    // TEST 4 : Survol d'un robot
    jeu.x_drone = 5;
    jeu.y_drone = 5;

    jeu.robots[0].x_robot = 6;
    jeu.robots[0].y_robot = 5;
    jeu.grille[5][6] = CASE_VIDE;

    assert(deplacerDrone(jeu.grille, &jeu.x_drone,
                         &jeu.y_drone, DROITE) == 1);

    assert(jeu.x_drone == 6 && jeu.y_drone == 5);

    printf("TEST 4 : Survol du robot OK\n");

    // TEST 5 : Detection du plastique
    jeu.grille[5][7] = DECHET;
    jeu.typesDechets[5][7] = TYPE_PLASTIQUE;

    assert(detecterDechets(&jeu) == 1);
    assert(jeu.statistiques.detectesParType[TYPE_PLASTIQUE] == 1);

    printf("TEST 5 : Detection du plastique OK\n");

    // TEST 6 : Nouveau dechet en zone exploree
    assert(jeu.explore[4][6] == 1);

    jeu.grille[4][6] = DECHET;
    jeu.typesDechets[4][6] = TYPE_VERRE;

    assert(detecterDechets(&jeu) == 1);
    assert(jeu.grille[4][6] == DECHET_DETECTE);
    assert(jeu.statistiques.totalDetectes == 2);

    printf("TEST 6 : Nouveau dechet en zone exploree OK\n");

    // TEST 7 : Memorisation de l'exploration
    jeu.x_drone = 15;
    jeu.y_drone = 10;

    detecterDechets(&jeu);

    assert(jeu.explore[4][6] == 1);
    assert(jeu.grille[4][6] == DECHET_DETECTE);

    printf("TEST 7 : Memorisation de l'exploration OK\n");

    // TEST 8 : Commande invalide
    assert(deplacerDrone(jeu.grille, &jeu.x_drone,
                         &jeu.y_drone, 'P') == 0);

    assert(jeu.x_drone == 15 && jeu.y_drone == 10);

    printf("TEST 8 : Commande invalide OK\n");

    printf("\nTOUS LES TESTS COMPLEMENTAIRES SONT REUSSIS\n");

    return 0;
}