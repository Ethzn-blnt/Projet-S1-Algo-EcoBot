#include <assert.h>
#include <stdio.h>
#include "drone.h"

int main(void)
{
    Jeu j = {0};
    j.grille[1][1] = j.grille[2][2] = DECHET;
    j.typesDechets[1][1] = TYPE_VERRE;
    j.typesDechets[2][2] = TYPE_PAPIER;
    assert(detecterDechets(&j)==1);
    assert(j.grille[1][1]==DECHET_DETECTE && j.grille[2][2]==DECHET);
    assert(j.explore[1][1] && !j.explore[2][2]);
    assert(detecterDechets(&j)==0 && j.statistiques.totalDetectes==1);
    assert(j.statistiques.detectesParType[TYPE_VERRE]==1);
    j.grille[0][1]=OBSTACLE;
    assert(!deplacerDrone(j.grille,&j.x_drone,&j.y_drone,'D'));
    assert(!deplacerDrone(j.grille,&j.x_drone,&j.y_drone,'Z'));
    assert(j.x_drone==0 && j.y_drone==0);
    assert(deplacerDrone(j.grille,&j.x_drone,&j.y_drone,'S'));
    assert(deplacerDrone(j.grille,&j.x_drone,&j.y_drone,'D'));
    assert(detecterDechets(&j)==1 && j.statistiques.detectesParType[TYPE_PAPIER]==1);
    puts("OK Drone : limites, obstacle, diagonale, exploration, deux types, scan sans doublon");
    return 0;
}
