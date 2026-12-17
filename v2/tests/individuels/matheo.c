#include <assert.h>
#include <stdio.h>
#include "robot.h"
#include "simulation.h"

// Doublures pour isoler robot.c. Ne jamais les lier a simulation.c.
int prioritaire(int x,int y) { return x==3 && y==3; }
void apresDeplacement(Jeu *j) { j->mouvements++; }
int gagne(const Jeu *j) { return j->statistiques.totalDeposes>=OBJECTIF; }

static void depart(Jeu *j)
{
    *j=(Jeu){0};
    for(int y=0;y<LIGNES;y++)
        for(int x=0;x<COLONNES;x++) j->grille[y][x]=CASE_VIDE;
    j->grille[CY][CX]=CENTRE_COLLECTE;
    for(int i=0;i<MAX_ROBOTS;i++) initialiser_robot(&j->robots[i],i+1,CX,CY);
}
int main(void)
{
    Jeu j;
    depart(&j);
    j.grille[CY][CX-1]=OBSTACLE;
    assert(!gerer_robot(&j,0,'Q') && j.mouvements==0 && j.robots[0].batterie==ENERGIE);
    j.grille[CY][CX-2]=DECHET_DETECTE;
    j.typesDechets[CY][CX-2]=TYPE_PAPIER;
    for(int k=0;k<8;k++) gerer_flotte_automatique(&j);
    assert(j.mouvements==8 && j.statistiques.totalDeposes==1 && j.score==15);
    depart(&j);
    j.grille[CY][CX-1]=j.grille[CY][CX+1]=j.grille[CY-1][CX]=DECHET_DETECTE;
    j.typesDechets[CY][CX-1]=j.typesDechets[CY][CX+1]=j.typesDechets[CY-1][CX]=TYPE_VERRE;
    assert(gerer_flotte_automatique(&j)==3);
    for(int i=0;i<3;i++) assert(j.robots[i].nb_dechets==1);
    gerer_flotte_automatique(&j);
    assert(j.statistiques.totalDeposes==3 && j.score==60);
    depart(&j);
    j.robots[0].nb_dechets=5;
    j.grille[CY][CX-1]=DECHET_DETECTE;
    assert(gerer_robot(&j,0,'Q'));
    assert(j.grille[CY][CX-1]==DECHET_DETECTE && j.robots[0].nb_dechets==5);
    assert(!gerer_robot(&j,1,'Q'));
    puts("OK Robots : obstacle, detour en 8 pas, trois prises et depots, capacite, collision");
    return 0;
}
