
#ifndef DRONE_H
#define DRONE_H

// Deplace le drone
// Retourne 1 si le deplacement reussit, 0 sinon
int deplacerDrone(int lignes, int colonnes,
                  char terrain[lignes][colonnes],
                  int *ligneDrone, int *colonneDrone,
                  char commande);

// Detecte les dechets autour du drone
void detecterDechets(int lignes, int colonnes,
                     char terrain[lignes][colonnes],
                     int ligneDrone, int colonneDrone);

#endif
