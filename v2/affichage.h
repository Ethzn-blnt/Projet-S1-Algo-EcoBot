#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include "types.h"

// Contrat commun. A la compilation, choisir affichage.c ou graphique.c.
typedef enum { MENU, PARTIE, PAUSE, VICTOIRE } Ecran;
void ouvrir(void);
void fermer(void);
char lireCommande(void);
void afficher(const Jeu *jeu, Ecran ecran);
unsigned long millisecondes(void);
void attendreImage(void);
#endif
