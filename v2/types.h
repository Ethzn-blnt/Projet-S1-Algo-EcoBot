
#ifndef TYPES_H
#define TYPES_H

// Dimensions de la reserve
#define LIGNES 14
#define COLONNES 22


#define CASE_VIDE '.'
#define OBSTACLE '#'
#define CENTRE_COLLECTE 'C'
#define STATION '+'
#define DECHET '*'
#define DECHET_DETECTE '?'
#define CAPACITE_MAX 5
#define MAX_ROBOTS 3
#define PROBA_APPARITION 3
#define ENERGIE 100
#define OBJECTIF 15
#define CX (COLONNES/2)
#define CY (LIGNES/2)
#define PERIODE_MS 300
#define MODE_MANUEL 0
#define MODE_AUTOMATIQUE 1
#define HAUT 'Z'
#define BAS 'S'
#define GAUCHE 'Q'
#define DROITE 'D'
#define DEPLACEMENT_REUSSI 1
#define DEPLACEMENT_REFUSE 0

typedef enum {
    TYPE_AUCUN, TYPE_PLASTIQUE, TYPE_PAPIER, TYPE_VERRE, NB_TYPES_DECHETS
} t_type_dechet;

typedef struct {
    int id, x_robot, y_robot;
    int nb_dechets, capacite_max, nb_collectes, batterie;
    int pointsSac; // Le score est credite uniquement au depot.
} Robot;

typedef struct {
    int totalApparus, totalDetectes, totalRamasses, totalDeposes;
    int detectesParType[NB_TYPES_DECHETS];
} t_statistiques;

typedef struct {
    char grille[LIGNES][COLONNES]; // Jamais de D ou R dans ce tableau.
    t_type_dechet typesDechets[LIGNES][COLONNES];
    int explore[LIGNES][COLONNES];
    int x_drone, y_drone, batterieDrone;
    Robot robots[MAX_ROBOTS];
    int selection; // -1 pour le drone, 0 a 2 pour les robots
    int mode, mouvements, score;
    t_statistiques statistiques;
    char message[112];
} Jeu;
#endif
