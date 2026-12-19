#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include "robot.h"
#include "simulation.h"
#include "drone.h"

// Doublures pour tester la reserve en attendant les deux autres modules.
static int scans, cycles;
void initialiser_robot(Robot *r,int id,int x,int y)
{
    *r=(Robot){0}; r->id=id; r->x_robot=x; r->y_robot=y; r->batterie=ENERGIE;
}
int verifier_deplacement(const Jeu *j,int x,int y)
{
    for(int k=0;k<MAX_ROBOTS;k++)
        if(j->robots[k].x_robot==x && j->robots[k].y_robot==y) return 0;
    return 1;
}
int detecterDechets(Jeu *j) { (void)j; scans++; return 0; }
int deplacerDrone(char g[LIGNES][COLONNES],int *x,int *y,char c)
{ (void)g; (void)y; if(c!='D')return 0; (*x)++; return 1; }
int ramasser_dechet(Jeu *j,Robot *r) { (void)j;(void)r;return 0; }
int gerer_flotte_automatique(Jeu *j) { (void)j;cycles++;return 0; }
int gerer_robot(Jeu *j,int n,char c) { (void)j;(void)n;(void)c;return 0; }

int main(void)
{
    Jeu j;
    srand(42); initialiserJeu(&j);
    assert(scans==1 && j.statistiques.totalApparus==39);
    assert(j.grille[CY][CX]==CENTRE_COLLECTE && j.selection==-1);
    assert(prioritaire(3,3) && !prioritaire(CX,CY));
    int stations=0, dechets=0;
    for(int y=0;y<LIGNES;y++) for(int x=0;x<COLONNES;x++){
        if(j.grille[y][x]==STATION) stations++;
        if(j.grille[y][x]==DECHET) dechets++;
        if(x%2 || y%2) assert(j.grille[y][x]!=OBSTACLE);
    }
    assert(stations==4 && dechets==39);
    traiterCommande(&j,'A'); cycleAutomatique(&j);
    assert(cycles==1 && j.mouvements==0);
    traiterCommande(&j,'2'); cycleAutomatique(&j);
    assert(j.selection==1 && !j.mode && cycles==1);
    traiterCommande(&j,'T');
    j.grille[j.y_drone][j.x_drone+1]=CASE_VIDE;
    assert(traiterCommande(&j,'D') && j.batterieDrone==ENERGIE-1 && scans==2);
    for(int y=0;y<LIGNES;y++) for(int x=0;x<COLONNES;x++) j.grille[y][x]=OBSTACLE;
    assert(!genererDechet(&j));
    j.statistiques.totalDeposes=OBJECTIF+1;
    assert(gagne(&j));
    puts("OK Reserve : 39 objets, 4 stations, passages, modes, batterie, carte pleine, victoire");
    return 0;
}
