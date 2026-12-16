#ifndef SIMULATION_H
#define SIMULATION_H
#include "types.h"
int prioritaire(int x, int y);
void initialiserJeu(Jeu *jeu);
int genererDechet(Jeu *jeu);
int traiterCommande(Jeu *jeu, char touche);
void apresDeplacement(Jeu *jeu);
void cycleAutomatique(Jeu *jeu);
int gagne(const Jeu *jeu);
#endif

