#ifndef ROBOT_H
#define ROBOT_H
#include "types.h"

void initialiser_robot(Robot *robot, int id, int x, int y);
int verifier_deplacement(const Jeu *jeu, int x, int y);
int verifier_capacite(const Robot *robot);
int ramasser_dechet(Jeu *jeu, Robot *robot);
int deposer_dechets(Jeu *jeu, Robot *robot);
int gerer_robot(Jeu *jeu, int i, char direction);
int gerer_flotte_automatique(Jeu *jeu);
#endif
