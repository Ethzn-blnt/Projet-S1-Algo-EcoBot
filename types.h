
#ifndef TYPES_H
#define TYPES_H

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
