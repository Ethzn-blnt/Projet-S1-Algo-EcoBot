
#ifndef TYPES_H
#define TYPES_H

//<<<<<<< HEAD
// ========================================
// 1. DIMENSIONS DE LA RESERVE
// ========================================

// Dimensions provisoires utilisees pour les tests
// A confirmer avec toute l'equipe
#define NB_LIGNES 6
#define NB_COLONNES 12

// ========================================
// 2. CONSTANTES DE LA SIMULATION
// ========================================

// Capacite maximale du robot
#define CAPACITE_ROBOT 5

// Une chance sur trois d'apparition
#define PROBA_APPARITION 3

// Rayon 1 = case du drone + 8 voisines
#define RAYON_DETECTION 1

// ========================================
// 3. SYMBOLES D'AFFICHAGE
// ========================================

#define SYMBOLE_LIBRE '.'
#define SYMBOLE_OBSTACLE '#'
#define SYMBOLE_CENTRE 'C'
#define SYMBOLE_DRONE 'D'
#define SYMBOLE_ROBOT 'R'
#define SYMBOLE_DEUX_ENGINS 'X'
#define SYMBOLE_DECHET '?'

// ========================================
// 4. TOUCHES DU CLAVIER
// ========================================

// Deplacements ZQSD
#define TOUCHE_HAUT 'z'
#define TOUCHE_GAUCHE 'q'
#define TOUCHE_BAS 's'
#define TOUCHE_DROITE 'd'

// Selection des engins et sortie
#define TOUCHE_DRONE 't'
#define TOUCHE_ROBOT 'r'
#define TOUCHE_QUITTER 'l'

// ========================================
// 5. TYPES DES DIRECTIONS
// ========================================

typedef enum
{
    DIR_HAUT,
    DIR_BAS,
    DIR_GAUCHE,
    DIR_DROITE
} t_direction;

// ========================================
// 6. ETATS DES DECHETS
// ========================================

typedef enum
{
    DECHET_AUCUN = 0,
    DECHET_CACHE = 1,
    DECHET_DETECTE = 2,
    DECHET_RAMASSE = 3,
    DECHET_DEPOSE = 4
} t_etat_dechet;

// ========================================
// 7. TYPES DE DECHETS
// Extension : categories de dechets
// ========================================

typedef enum
{
    TYPE_AUCUN = 0,
    TYPE_PLASTIQUE,
    TYPE_PAPIER,
    TYPE_VERRE,
    NB_TYPES_DECHETS
} t_type_dechet;

// ========================================
// 8. COORDONNEES
// ========================================

typedef struct
{
    int ligne;
    int colonne;
} t_position;

// ========================================
// 9. STRUCTURE DU DRONE
// ========================================

typedef struct
{
    t_position position;
} t_drone;

// ========================================
// 10. STRUCTURE DU ROBOT
// ========================================

typedef struct
{
    t_position position;
    int chargement;
} t_robot;

// ========================================
// 11. ENGIN SELECTIONNE
// ========================================

typedef enum
{
    ENGIN_DRONE = 'D',
    ENGIN_ROBOT = 'R'
} t_engin_selectionne;

// ========================================
// 12. STATISTIQUES DE LA SIMULATION
// ========================================

typedef struct
{
    int totalApparus;
    int totalDetectes;
    int totalRamasses;
    int totalDeposes;

    // Pour l'extension des types
    int detectesParType[NB_TYPES_DECHETS];

} t_statistiques;

// ========================================
// 13. STRUCTURE DE LA RESERVE
// ========================================

typedef struct
{
    // Terrain : libre, obstacle, centre
    char terrain[NB_LIGNES][NB_COLONNES];

    // Etat de chaque dechet
    int etatDechets[NB_LIGNES][NB_COLONNES];

    // Type de chaque dechet
    t_type_dechet typesDechets[NB_LIGNES][NB_COLONNES];

    // Positions et informations des engins
    t_drone drone;
    t_robot robot;

    // Compteurs communs
    t_statistiques statistiques;

} t_reserve;
//=======
// Dimensions de la reserve naturelle
#define LIGNES 6
#define COLONNES 12

// Representation des elements du terrain
#define CASE_VIDE '.'
#define OBSTACLE '#'
#define CENTRE_COLLECTE 'C'
#define DECHET '*'
#define DECHET_DETECTE '?'

// Representation des engins
#define SYMBOLE_DRONE 'D'
#define SYMBOLE_ROBOT 'R'
#define SYMBOLE_SUPERPOSITION 'X'

// Caracteristiques des robots
#define CAPACITE_MAX 5
#define MAX_ROBOTS 3

// Modes de fonctionnement
#define MODE_MANUEL 0
#define MODE_AUTOMATIQUE 1

// Commandes de deplacement
#define HAUT 'Z'
#define BAS 'S'
#define GAUCHE 'Q'
#define DROITE 'D'

// Resultats des deplacements
#define DEPLACEMENT_REUSSI 1
#define DEPLACEMENT_REFUSE 0

#endif
