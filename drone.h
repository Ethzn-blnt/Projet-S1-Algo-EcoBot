
#ifndef DRONE_H
#define DRONE_H

#include "types.h"

// Deplace le drone
// Retourne 1 si le deplacement reussit, 0 sinon
int deplacerDrone(char grille[LIGNES][COLONNES],
                  int *x_drone, int *y_drone,
                  char commande);

// Detecte les dechets sur les neuf cases autour du drone
void detecterDechets(char grille[LIGNES][COLONNES],
                     int x_drone, int y_drone);

#endif
