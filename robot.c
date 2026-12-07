#include <stdio.h>
#include <ctype.h>
#include "robot.h"

/* Structure interne pour le calcul du plus court chemin (BFS) */
typedef struct {
    int x;
    int y;
} Coordonnee;

void initialiser_robot(Robot *robot, int id, char grille[LIGNES][COLONNES],
                       int x_init, int y_init, int x_centre, int y_centre) {
    robot->id = id;
    robot->x_robot = x_init;
    robot->y_robot = y_init;
    robot->nb_dechets = 0;
    robot->capacite_max = CAPACITE_MAX;
    robot->nb_collectes = 0;
    robot->x_centre = x_centre;
    robot->y_centre = y_centre;

    /* Placer le centre de collecte s'il n'est pas encore sur la grille */
    if (x_centre >= 0 && x_centre < COLONNES && y_centre >= 0 && y_centre < LIGNES) {
        if (grille[y_centre][x_centre] == CASE_VIDE) {
            grille[y_centre][x_centre] = CENTRE_COLLECTE;
        }
    }

    /* Mémoriser le contenu de la case initiale avant d'y afficher le robot */
    if (x_init == x_centre && y_init == y_centre) {
        robot->case_sous = CENTRE_COLLECTE;
    } else {
        robot->case_sous = grille[y_init][x_init];
    }

    grille[y_init][x_init] = SYMBOLE_ROBOT;
}

int verifier_deplacement(char grille[LIGNES][COLONNES], int x_cible, int y_cible) {
    /* 1. Vérifier les limites de la grille (6x12) */
    if (x_cible < 0 || x_cible >= COLONNES || y_cible < 0 || y_cible >= LIGNES) {
        return 0;
    }

    /* 2. Vérifier les obstacles et les autres engins (drone ou autre robot) */
    char case_cible = grille[y_cible][x_cible];
    if (case_cible == OBSTACLE || case_cible == SYMBOLE_DRONE || case_cible == SYMBOLE_ROBOT) {
        return 0;
    }

    return 1;
}

int deplacer_robot(Robot *robot, char grille[LIGNES][COLONNES], char direction) {
    int nouveau_x = robot->x_robot;
    int nouveau_y = robot->y_robot;
    char dir = (char)toupper((unsigned char)direction);

    switch (dir) {
        case 'Z': nouveau_y--; break; /* Haut */
        case 'S': nouveau_y++; break; /* Bas */
        case 'Q': nouveau_x--; break; /* Gauche */
        case 'D': nouveau_x++; break; /* Droite */
        default:  return 0;
    }

    if (!verifier_deplacement(grille, nouveau_x, nouveau_y)) {
        return 0;
    }

    /* Restaurer l'ancienne case sous le robot */
    if (robot->x_robot == robot->x_centre && robot->y_robot == robot->y_centre) {
        grille[robot->y_robot][robot->x_robot] = CENTRE_COLLECTE;
    } else {
        grille[robot->y_robot][robot->x_robot] = robot->case_sous;
    }

    /* Mémoriser le contenu de la nouvelle case et placer le robot */
    robot->case_sous = grille[nouveau_y][nouveau_x];
    robot->x_robot = nouveau_x;
    robot->y_robot = nouveau_y;
    grille[robot->y_robot][robot->x_robot] = SYMBOLE_ROBOT;

    return 1;
}

int verifier_capacite(const Robot *robot) {
    return (robot->nb_dechets < robot->capacite_max);
}

void ramasser_dechet(Robot *robot, char grille[LIGNES][COLONNES]) {
    (void)grille;

    /* Ramassage automatique uniquement si déchet détecté ('?') et place libre */
    if (robot->case_sous == DECHET_DETECTE) {
        if (verifier_capacite(robot)) {
            robot->nb_dechets++;
            robot->case_sous = CASE_VIDE;
            printf("[Robot %d] Dechet ramasse (%d/%d)\n",
                   robot->id, robot->nb_dechets, robot->capacite_max);
        } else {
            printf("[Robot %d] Capacite max atteinte (%d/%d) !\n",
                   robot->id, robot->nb_dechets, robot->capacite_max);
        }
    }
}

void deposer_dechets(Robot *robot) {
    if (robot->x_robot == robot->x_centre && robot->y_robot == robot->y_centre) {
        if (robot->nb_dechets > 0) {
            robot->nb_collectes += robot->nb_dechets;
            printf("[Robot %d] %d dechet(s) depose(s) au centre ! (Total robot : %d)\n",
                   robot->id, robot->nb_dechets, robot->nb_collectes);
            robot->nb_dechets = 0;
        }
    }
}

int gerer_robot(Robot *robot, char grille[LIGNES][COLONNES], char direction) {
    int reussi = deplacer_robot(robot, grille, direction);
    if (reussi) {
        ramasser_dechet(robot, grille);
        deposer_dechets(robot);
    } else {
        printf("[Robot %d] Deplacement impossible !\n", robot->id);
    }
    return reussi;
}

/* --- Fonctions pour le mode automatique et multi-robots --- */

/**
 * Trouve la prochaine direction ('Z', 'Q', 'S', 'D') pour atteindre soit :
 * - le centre de collecte (si chercher_centre == 1)
 * - le déchet détecté ('?') le plus proche (si chercher_centre == 0)
 * Retourne '\0' si aucun chemin n'est trouvé.
 */
static char calculer_prochaine_direction(const Robot *robot, char grille[LIGNES][COLONNES], int chercher_centre) {
    int visite[LIGNES][COLONNES] = {0};
    Coordonnee parent[LIGNES][COLONNES];
    Coordonnee file[LIGNES * COLONNES];
    int debut = 0, fin = 0;

    /* Directions : Haut (Z), Bas (S), Gauche (Q), Droite (D) */
    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {-1, 1, 0, 0};

    file[fin++] = (Coordonnee){robot->x_robot, robot->y_robot};
    visite[robot->y_robot][robot->x_robot] = 1;
    parent[robot->y_robot][robot->x_robot] = (Coordonnee){-1, -1};

    Coordonnee cible = {-1, -1};

    while (debut < fin) {
        Coordonnee courant = file[debut++];

        /* Vérifier si on a atteint l'objectif */
        if (chercher_centre) {
            if (courant.x == robot->x_centre && courant.y == robot->y_centre) {
                cible = courant;
                break;
            }
        } else {
            if (grille[courant.y][courant.x] == DECHET_DETECTE) {
                cible = courant;
                break;
            }
        }

        /* Explorer les 4 voisins */
        for (int i = 0; i < 4; i++) {
            int nx = courant.x + dx[i];
            int ny = courant.y + dy[i];

            if (nx >= 0 && nx < COLONNES && ny >= 0 && ny < LIGNES && !visite[ny][nx]) {
                /* On peut traverser les cases libres, déchets, centre, ou le centre cible */
                int est_centre = (nx == robot->x_centre && ny == robot->y_centre);
                if (verifier_deplacement(grille, nx, ny) || (chercher_centre && est_centre)) {
                    visite[ny][nx] = 1;
                    parent[ny][nx] = courant;
                    file[fin++] = (Coordonnee){nx, ny};
                }
            }
        }
    }

    /* Aucun objectif atteignable */
    if (cible.x == -1) {
        return '\0';
    }

    /* Remonter jusqu'au premier pas depuis la position actuelle du robot */
    Coordonnee pas = cible;
    while (parent[pas.y][pas.x].x != robot->x_robot || parent[pas.y][pas.x].y != robot->y_robot) {
        pas = parent[pas.y][pas.x];
        if (pas.x == -1) return '\0';
    }

    if (pas.y < robot->y_robot) return 'Z';
    if (pas.y > robot->y_robot) return 'S';
    if (pas.x < robot->x_robot) return 'Q';
    if (pas.x > robot->x_robot) return 'D';

    return '\0';
}

int deplacer_robot_automatique(Robot *robot, char grille[LIGNES][COLONNES]) {
    char dir = '\0';

    /* 1. Si le robot est plein (5/5), priorité absolue : retour au centre */
    if (!verifier_capacite(robot)) {
        dir = calculer_prochaine_direction(robot, grille, 1);
    } else {
        /* 2. Sinon, chercher le déchet détecté ('?') le plus proche */
        dir = calculer_prochaine_direction(robot, grille, 0);

        /* 3. S'il n'y a aucun déchet détecté mais que le robot transporte des déchets, rentrer vider */
        if (dir == '\0' && robot->nb_dechets > 0) {
            dir = calculer_prochaine_direction(robot, grille, 1);
        }
    }

    if (dir != '\0') {
        int reussi = deplacer_robot(robot, grille, dir);
        if (reussi) {
            ramasser_dechet(robot, grille);
            deposer_dechets(robot);
            return 1;
        }
    }

    return 0; /* Le robot attend sur place (aucun déchet détecté ou passage bloqué) */
}

int gerer_flotte_automatique(Robot robots[], int nb_robots, char grille[LIGNES][COLONNES]) {
    int nb_deplacements = 0;
    for (int i = 0; i < nb_robots; i++) {
        nb_deplacements += deplacer_robot_automatique(&robots[i], grille);
    }
    return nb_deplacements;
}