#include <stdio.h>
#include <ctype.h>
#include "robot.h"
#include "simulation.h"

/* Structure interne pour le calcul du plus court chemin (BFS) */
typedef struct {
    int x;
    int y;
} Coordonnee;

static int points_pour_type(t_type_dechet type) {
    switch (type) {
        case TYPE_PLASTIQUE: return 10;
        case TYPE_PAPIER:    return 15;
        case TYPE_VERRE:     return 20;
        default:             return 10;
    }
}

void initialiser_robot(Robot *robot, int id, int x, int y) {
    robot->id = id;
    robot->x_robot = x;
    robot->y_robot = y;
    robot->nb_dechets = 0;
    robot->capacite_max = CAPACITE_MAX;
    robot->nb_collectes = 0;
    robot->batterie = ENERGIE;
    robot->pointsSac = 0;
}

int verifier_deplacement(const Jeu *jeu, int x, int y) {
    /* 1. Verifier les limites de la grille */
    if (x < 0 || x >= COLONNES || y < 0 || y >= LIGNES) {
        return 0;
    }

    /* 2. Verifier les obstacles */
    if (jeu->grille[y][x] == OBSTACLE) {
        return 0;
    }

    /* 3. Plusieurs robots peuvent etre sur le centre (CX, CY), mais pas ailleurs */
    if (!(x == CX && y == CY)) {
        for (int i = 0; i < MAX_ROBOTS; i++) {
            if (jeu->robots[i].x_robot == x && jeu->robots[i].y_robot == y) {
                return 0;
            }
        }
    }

    /* 4. Verifier la collision avec le drone (sauf au centre) */
    if (!(x == CX && y == CY) && jeu->x_drone == x && jeu->y_drone == y) {
        return 0;
    }

    return 1;
}

int verifier_capacite(const Robot *robot) {
    return (robot->nb_dechets < robot->capacite_max);
}

int ramasser_dechet(Jeu *jeu, Robot *robot) {
    int x = robot->x_robot;
    int y = robot->y_robot;

    /* Ramassage uniquement sur un dechet detecte ('?') */
    if (jeu->grille[y][x] == DECHET_DETECTE) {
        if (verifier_capacite(robot)) {
            t_type_dechet type = jeu->typesDechets[y][x];
            int points = points_pour_type(type);
            if(prioritaire(x,y)) {
                points += 10;
            }
            robot->nb_dechets++;
            robot->pointsSac += points;
            jeu->grille[y][x] = CASE_VIDE;
            jeu->typesDechets[y][x] = TYPE_AUCUN;
            jeu->statistiques.totalRamasses++;
            return 1;
        }
    }
    return 0;
}

int deposer_dechets(Jeu *jeu, Robot *robot) {
    if (robot->x_robot == CX && robot->y_robot == CY) {
        if (robot->nb_dechets > 0) {
            int nb = robot->nb_dechets;
            robot->nb_collectes += nb;
            jeu->score += robot->pointsSac;
            jeu->statistiques.totalDeposes += nb;
            robot->nb_dechets = 0;
            robot->pointsSac = 0;
            return nb;
        }
    }
    return 0;
}

int gerer_robot(Jeu *jeu, int i, char direction) {
    if (i < 0 || i >= MAX_ROBOTS) {
        return DEPLACEMENT_REFUSE;
    }

    Robot *robot = &jeu->robots[i];
    if (robot->batterie <= 0) {
        return DEPLACEMENT_REFUSE;
    }

    int nouveau_x = robot->x_robot;
    int nouveau_y = robot->y_robot;
    char dir = (char)toupper((unsigned char)direction);

    switch (dir) {
        case HAUT:   nouveau_y--; break;
        case BAS:    nouveau_y++; break;
        case GAUCHE: nouveau_x--; break;
        case DROITE: nouveau_x++; break;
        default:     return DEPLACEMENT_REFUSE;
    }

    if (!verifier_deplacement(jeu, nouveau_x, nouveau_y)) {
        return DEPLACEMENT_REFUSE;
    }

    robot->x_robot = nouveau_x;
    robot->y_robot = nouveau_y;
    robot->batterie--;

    /* Recharge sur une station ou au centre */
    char case_actuelle = jeu->grille[nouveau_y][nouveau_x];
    if (case_actuelle == STATION || (nouveau_x == CX && nouveau_y == CY)) {
        robot->batterie = ENERGIE;
    }

    ramasser_dechet(jeu, robot);
    deposer_dechets(jeu, robot);
    apresDeplacement(jeu);
    return DEPLACEMENT_REUSSI;
}

/* --- Fonctions internes pour le mode automatique (BFS) --- */

static char calculer_prochaine_direction(const Jeu *jeu, const Robot *robot,
                                         int chercher_centre,
                                          int reserve[LIGNES][COLONNES]) {
    int visite[LIGNES][COLONNES] = {0};
    Coordonnee parent[LIGNES][COLONNES];
    Coordonnee file[LIGNES * COLONNES];
    int debut = 0, fin = 0;

    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {-1, 1, 0, 0};

    file[fin++] = (Coordonnee){robot->x_robot, robot->y_robot};
    visite[robot->y_robot][robot->x_robot] = 1;
    parent[robot->y_robot][robot->x_robot] = (Coordonnee){-1, -1};

    Coordonnee cible = {-1, -1};

    while (debut < fin) {
        Coordonnee courant = file[debut++];

        if (chercher_centre) {
            if (courant.x == CX && courant.y == CY) {
                cible = courant;
                break;
            }
        } else {
            if (jeu->grille[courant.y][courant.x] == DECHET_DETECTE &&
                !reserve[courant.y][courant.x]) {
                cible = courant;
                break;
            }
        }

        for (int k = 0; k < 4; k++) {
            int nx = courant.x + dx[k];
            int ny = courant.y + dy[k];

            if (nx >= 0 && nx < COLONNES && ny >= 0 && ny < LIGNES && !visite[ny][nx]) {
                if (verifier_deplacement(jeu, nx, ny)) {
                    visite[ny][nx] = 1;
                    parent[ny][nx] = courant;
                    file[fin++] = (Coordonnee){nx, ny};
                }
            }
        }
    }

    if (cible.x == -1) {
        return '\0';
    }

    Coordonnee pas = cible;
    while (parent[pas.y][pas.x].x != robot->x_robot || parent[pas.y][pas.x].y != robot->y_robot) {
        pas = parent[pas.y][pas.x];
        if (pas.x == -1) return '\0';
    }

    if (pas.y < robot->y_robot) return HAUT;
    if (pas.y > robot->y_robot) return BAS;
    if (pas.x < robot->x_robot) return GAUCHE;
    if (pas.x > robot->x_robot) return DROITE;

    return '\0';
}

/* Marque la cible choisie par un robot comme reservee pour eviter que 2 robots visent le meme dechet */
static void reserver_dechet_le_plus_proche(const Jeu *jeu, const Robot *robot,
                                           int reserve[LIGNES][COLONNES]) {
    int visite[LIGNES][COLONNES] = {0};
    Coordonnee file[LIGNES * COLONNES];
    int debut = 0, fin = 0;

    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {-1, 1, 0, 0};

    file[fin++] = (Coordonnee){robot->x_robot, robot->y_robot};
    visite[robot->y_robot][robot->x_robot] = 1;

    while (debut < fin) {
        Coordonnee courant = file[debut++];
        if (jeu->grille[courant.y][courant.x] == DECHET_DETECTE &&
            !reserve[courant.y][courant.x]) {
            reserve[courant.y][courant.x] = 1;
            return;
        }
        for (int k = 0; k < 4; k++) {
            int nx = courant.x + dx[k];
            int ny = courant.y + dy[k];
            if (nx >= 0 && nx < COLONNES && ny >= 0 && ny < LIGNES && !visite[ny][nx]) {
                if (verifier_deplacement(jeu, nx, ny)) {
                    visite[ny][nx] = 1;
                    file[fin++] = (Coordonnee){nx, ny};
                }
            }
        }
    }
}

int gerer_flotte_automatique(Jeu *jeu) {
    int nb_deplacements = 0;
    int reserve[LIGNES][COLONNES] = {0};

    for (int i = 0; i < MAX_ROBOTS; i++) {
        Robot *robot = &jeu->robots[i];
        char dir = '\0';

        // retour prioritaire si plein ou batterie en dessous de 25% 

        if (!verifier_capacite(robot) || robot->batterie <= ENERGIE /4) {
            dir = calculer_prochaine_direction(jeu, robot, 1, reserve);
        } else {
            dir = calculer_prochaine_direction(jeu, robot, 0, reserve);
            if (dir != '\0') {
                reserver_dechet_le_plus_proche(jeu, robot, reserve);
            } else if (robot->nb_dechets > 0) {
                dir = calculer_prochaine_direction(jeu, robot, 1, reserve);
            }
        }

        if (dir != '\0') {
            nb_deplacements += gerer_robot(jeu, i, dir);
        }
    }

    return nb_deplacements;
}