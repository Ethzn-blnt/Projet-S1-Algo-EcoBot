
#ifndef TYPES_H
#define TYPES_H

// Dimensions de la reserve
#define LIGNES 6
#define COLONNES 12

// Autres noms conserves pour compatibilite
#define NB_LIGNES LIGNES
#define NB_COLONNES COLONNES

// Symboles du terrain
#define CASE_VIDE '.'
#define OBSTACLE '#'
#define CENTRE_COLLECTE 'C'
#define DECHET '*'
#define DECHET_DETECTE '?'

// Symboles des engins
#define SYMBOLE_DRONE 'D'
#define SYMBOLE_ROBOT 'R'
#define SYMBOLE_SUPERPOSITION 'X'

// Autres noms pour l'affichage
#define SYMBOLE_LIBRE CASE_VIDE
#define SYMBOLE_OBSTACLE OBSTACLE
#define SYMBOLE_CENTRE CENTRE_COLLECTE
#define SYMBOLE_DECHET DECHET_DETECTE
#define SYMBOLE_DEUX_ENGINS SYMBOLE_SUPERPOSITION

// Regles de la simulation
#define CAPACITE_MAX 5
#define CAPACITE_ROBOT CAPACITE_MAX
#define MAX_ROBOTS 3
#define PROBA_APPARITION 3
#define RAYON_DETECTION 1

// Modes
#define MODE_MANUEL 0
#define MODE_AUTOMATIQUE 1

// Deplacements
#define HAUT 'Z'
#define BAS 'S'
#define GAUCHE 'Q'
#define DROITE 'D'

// Commandes du joueur
#define TOUCHE_HAUT HAUT
#define TOUCHE_BAS BAS
#define TOUCHE_GAUCHE GAUCHE
#define TOUCHE_DROITE DROITE
#define TOUCHE_ROBOT 'R'
#define TOUCHE_DRONE 'T'
#define TOUCHE_QUITTER 'L'

// Resultat des mouvements
#define DEPLACEMENT_REUSSI 1
#define DEPLACEMENT_REFUSE 0

// Directions
typedef enum
{
    DIR_HAUT,
    DIR_BAS,
    DIR_GAUCHE,
    DIR_DROITE
} t_direction;

// Etats numeriques (pour une eventuelle
// gestion separee des dechets)
typedef enum
{
    ETAT_DECHET_AUCUN = 0,
    ETAT_DECHET_CACHE = 1,
    ETAT_DECHET_DETECTE = 2,
    ETAT_DECHET_RAMASSE = 3,
    ETAT_DECHET_DEPOSE = 4
} t_etat_dechet;

// Extension : categories de dechets
typedef enum
{
    TYPE_AUCUN = 0,
    TYPE_PLASTIQUE,
    TYPE_PAPIER,
    TYPE_VERRE,
    NB_TYPES_DECHETS
} t_type_dechet;

// Coordonnees
typedef struct
{
    int ligne;
    int colonne;
} t_position;

// Structures preparatoires
typedef struct
{
    t_position position;
} t_drone;

typedef struct
{
    t_position position;
    int chargement;
} t_robot;

typedef enum
{
    ENGIN_DRONE = 'D',
    ENGIN_ROBOT = 'R'
} t_engin_selectionne;

typedef struct
{
    int totalApparus;
    int totalDetectes;
    int totalRamasses;
    int totalDeposes;
    int detectesParType[NB_TYPES_DECHETS];
} t_statistiques;

typedef struct
{
    char terrain[LIGNES][COLONNES];
    int etatDechets[LIGNES][COLONNES];
    t_type_dechet typesDechets[LIGNES][COLONNES];

    t_drone drone;
    t_robot robot;
    t_statistiques statistiques;
} t_reserve;

#endif
