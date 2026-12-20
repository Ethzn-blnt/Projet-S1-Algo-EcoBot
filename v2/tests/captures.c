#include <stdlib.h>
#include "raylib.h"
#include "affichage.h"
#include "simulation.h"
static void capture(Jeu *j,Ecran e,const char *nom){
    afficher(j,e);
    afficher(j,e);
    Image im=LoadImageFromScreen();
    ExportImage(im,nom);
    UnloadImage(im);
}
int main(void){
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    ouvrir();
    Jeu j;
    srand(42);
    initialiserJeu(&j);
    capture(&j,MENU,"menu.png");
    traiterCommande(&j,'A');
    capture(&j,PARTIE,"debut.png");
    cycleAutomatique(&j);
    capture(&j,PARTIE,"flotte.png");
    for(int k=0;k<70;k++) cycleAutomatique(&j);
    capture(&j,PARTIE,"depot.png");
    for(int k=0;k<2000 && !gagne(&j);k++){
        if(j.batterieDrone==0) traiterCommande(&j,'B');
        traiterCommande(&j,"ZQSD"[rand()%4]);
        cycleAutomatique(&j);
    }
    if(gagne(&j)) capture(&j,VICTOIRE,"victoire.png");
    fermer();
    return 0;
}

