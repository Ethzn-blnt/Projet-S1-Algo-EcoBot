#ifndef ROBOT_H
#define ROBOT_H

/* Dimensions de la réserve naturelle */
#define LIGNES 6
#define COLONNES 12

/* Capacité maximale d'un robot et taille de la flotte */
#define CAPACITE_MAX 5
#define MAX_ROBOTS 3

/* Modes de fonctionnement */
#define MODE_MANUEL 0
#define MODE_AUTOMATIQUE 1

/* Symboles harmonisés avec affichage.c (Ethan) */
#define CASE_VIDE '.'
#define SYMBOLE_ROBOT 'R'
#define SYMBOLE_DRONE 'D'
#define OBSTACLE '#'
#define CENTRE_COLLECTE 'C'
#define DECHET_DETECTE '?'  /* Représenté par '?' dans l'affichage d'Ethan */

/* Structure représentant un robot de collecte */
typedef struct {
    int id;             /* Identifiant du robot (0, 1, ...) */
    int x_robot;        /* Position horizontale (colonne : 0 à 11) */
    int y_robot;        /* Position verticale (ligne : 0 à 5) */
    int nb_dechets;     /* Nombre de déchets transportés (0 à 5) */
    int capacite_max;   /* Capacité maximale fixée à 5 */
    int nb_collectes;   /* Nombre total de déchets déposés au centre par ce robot */
    int x_centre;       /* Position horizontale du centre de collecte */
    int y_centre;       /* Position verticale du centre de collecte */
    char case_sous;     /* Élément présent sous le robot ('.', 'C', ou '?') */
} Robot;

/* --- Initialisation --- */

/**
 * Initialise un robot à une position donnée et l'affiche sur la grille.
 */
void initialiser_robot(Robot *robot, int id, char grille[LIGNES][COLONNES],
                       int x_init, int y_init, int x_centre, int y_centre);

/* --- Vérifications et actions de base --- */

/**
 * Vérifie si la case cible est dans les limites (6x12) et libre d'obstacles
 * ou d'autres engins ('#', 'D', 'R').
 */
int verifier_deplacement(char grille[LIGNES][COLONNES], int x_cible, int y_cible);

/**
 * Déplace un robot d'une case selon la direction ('Z', 'Q', 'S', 'D').
 * Retourne 1 si le déplacement a réussi, 0 sinon.
 */
int deplacer_robot(Robot *robot, char grille[LIGNES][COLONNES], char direction);

/**
 * Retourne 1 si le robot a encore de la place (< 5), 0 s'il est plein.
 */
int verifier_capacite(const Robot *robot);

/**
 * Ramasse automatiquement un déchet détecté ('?') si la capacité le permet.
 */
void ramasser_dechet(Robot *robot, char grille[LIGNES][COLONNES]);

/**
 * Dépose tous les déchets transportés si le robot est sur le centre de collecte.
 */
void deposer_dechets(Robot *robot);

/* --- Gestion des modes (Manuel & Automatique Multi-Robots) --- */

/**
 * Pilote un robot en mode manuel (direction ZQSD) + ramassage/dépôt.
 * Retourne 1 si le robot s'est déplacé, 0 sinon.
 */
int gerer_robot(Robot *robot, char grille[LIGNES][COLONNES], char direction);

/**
 * Calcule et exécute un pas autonome pour un robot :
 * - Retourne au centre ('C') s'il est plein (5/5) ou s'il n'y a plus de déchets
 *   détectés alors qu'il transporte au moins 1 déchet.
 * - Sinon, se dirige vers le déchet détecté ('?') le plus proche en évitant les obstacles.
 * Retourne 1 si le robot a effectué un déplacement, 0 sinon.
 */
int deplacer_robot_automatique(Robot *robot, char grille[LIGNES][COLONNES]);

/**
 * Fait agir toute la flotte de robots en mode automatique (coopération).
 * Retourne le nombre de robots ayant réussi un déplacement durant ce tour.
 */
int gerer_flotte_automatique(Robot robots[], int nb_robots, char grille[LIGNES][COLONNES]);

#endif /* ROBOT_H */