#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "simulation.h"
#include "drone.h"
#include "robot.h"

static void vide(Jeu *j)
{
    *j = (Jeu){0};
    for (int y=0;y<LIGNES;y++)
        for(int x=0;x<COLONNES;x++) j->grille[y][x]=CASE_VIDE;
    j->grille[CY][CX]=CENTRE_COLLECTE;
    j->selection=-1;
    j->batterieDrone=100;
    for(int k=0;k<3;k++) initialiser_robot(&j->robots[k],k+1,CX,CY);
}

static void verifier(const Jeu *j)
{
    int charge=0,livres=0,sol=0,visibles=0;
    for(int y=0;y<LIGNES;y++) for(int x=0;x<COLONNES;x++){
        char s=j->grille[y][x];
        if(s==DECHET || s==DECHET_DETECTE) sol++;
        if(s==DECHET_DETECTE) visibles++;
    }
    for(int i=0;i<3;i++){
        Robot r=j->robots[i];
        assert(r.nb_dechets>=0 && r.nb_dechets<=5 && r.batterie>=0 && r.batterie<=100);
        assert(j->grille[r.y_robot][r.x_robot]!=OBSTACLE);
        charge+=r.nb_dechets;
        livres+=r.nb_collectes;
        if(r.x_robot!=CX || r.y_robot!=CY)
            for(int k=0;k<i;k++)
                assert(r.x_robot!=j->robots[k].x_robot || r.y_robot!=j->robots[k].y_robot);
    }
    assert(j->statistiques.totalApparus==sol+charge+livres);
    assert(j->statistiques.totalDetectes==visibles+charge+livres);
    assert(j->statistiques.totalRamasses==charge+livres);
    assert(j->statistiques.totalDeposes==livres);
    assert(j->grille[CY][CX]==CENTRE_COLLECTE);
}

int main(void)
{
    Jeu j;
    srand(42);
    vide(&j);
    traiterCommande(&j,'R');
    traiterCommande(&j,'3');
    cycleAutomatique(&j);
    assert(j.selection==2 && j.mouvements==0 && !j.mode);
    j.grille[CY][CX+1]=OBSTACLE;
    assert(!traiterCommande(&j,'D') && j.robots[2].batterie==100);
    assert(!j.mouvements && !j.statistiques.totalApparus);
    puts("01 OK  Selection manuelle et obstacle sans consommation");
    traiterCommande(&j,'T');
    assert(!traiterCommande(&j,'Q'));
    j.grille[1][1]=j.grille[2][2]=DECHET;
    j.typesDechets[1][1]=TYPE_VERRE;
    assert(detecterDechets(&j)==1 && detecterDechets(&j)==0);
    assert(j.grille[2][2]==DECHET && j.explore[1][1] && !j.explore[2][2]);
    assert(j.statistiques.detectesParType[TYPE_VERRE]==1);
    puts("02 OK  Coin, diagonale, brouillard et absence de double comptage");
    vide(&j);
    traiterCommande(&j,'1');
    j.grille[CY][CX-1]=DECHET;
    assert(traiterCommande(&j,'Q') && !j.robots[0].nb_dechets);
    assert(j.grille[CY][CX-1]==DECHET);
    j.grille[CY][CX-1]=DECHET_DETECTE;
    j.typesDechets[CY][CX-1]=TYPE_PAPIER;
    assert(ramasser_dechet(&j,&j.robots[0]));
    assert(j.score==0 && j.robots[0].nb_dechets==1);
    traiterCommande(&j,'2');
    assert(!traiterCommande(&j,'Q'));
    traiterCommande(&j,'1');
    assert(traiterCommande(&j,'D') && j.score==15 && j.statistiques.totalDeposes==1);
    assert(!deposer_dechets(&j,&j.robots[0]));
    puts("03 OK  Dechet cache, occupation, depot unique et score");
    j.robots[0].nb_dechets=5;
    j.grille[CY][CX-1]=DECHET_DETECTE;
    assert(traiterCommande(&j,'Q') && j.grille[CY][CX-1]==DECHET_DETECTE);
    assert(j.robots[0].nb_dechets==5);
    traiterCommande(&j,'A');
    cycleAutomatique(&j);
    assert(!j.robots[0].nb_dechets && j.robots[0].nb_collectes==6);
    puts("04 OK  Sixieme dechet conserve et retour automatique a 5/5");
    vide(&j);
    j.grille[0][1]=STATION;
    j.batterieDrone=1;
    assert(traiterCommande(&j,'D') && j.batterieDrone==100);
    j.batterieDrone=0;
    assert(!traiterCommande(&j,'S'));
    traiterCommande(&j,'B');
    assert(j.score==-25 && j.batterieDrone==40 && j.mouvements==1);
    j.grille[CY-1][CX]=STATION;
    traiterCommande(&j,'2');
    j.robots[1].batterie=1;
    assert(traiterCommande(&j,'Z') && j.robots[1].batterie==100);
    puts("05 OK  Station drone et robot, batterie vide et secours");
    vide(&j);
    j.grille[CY][CX-1]=OBSTACLE;
    j.grille[CY][CX-2]=DECHET_DETECTE;
    traiterCommande(&j,'A');
    for(int i=0;i<4;i++) cycleAutomatique(&j);
    assert(j.statistiques.totalRamasses==1 && j.mouvements==4);
    for(int i=0;i<4;i++) cycleAutomatique(&j);
    assert(j.statistiques.totalDeposes==1 && j.mouvements==8);
    traiterCommande(&j,'M');
    cycleAutomatique(&j);
    assert(!j.mode && j.mouvements==8);
    puts("06 OK  Detour minimal : 4 pas aller et 4 retour, puis arret");
    vide(&j);
    j.grille[CY-1][CX]=j.grille[CY][CX+1]=j.grille[CY][CX-1]=DECHET_DETECTE;
    traiterCommande(&j,'A');
    cycleAutomatique(&j);
    for(int k=0;k<3;k++) assert(j.robots[k].nb_dechets==1);
    cycleAutomatique(&j);
    assert(j.statistiques.totalDeposes==3);
    puts("07 OK  Trois objectifs distincts et centre partage");
    vide(&j);
    for(int y=0;y<LIGNES;y++) for(int x=0;x<COLONNES;x++) j.grille[y][x]=OBSTACLE;
    assert(!genererDechet(&j));
    assert(!gerer_flotte_automatique(&j));
    puts("08 OK  Aucun emplacement disponible, aucune boucle infinie");
    vide(&j);
    Robot *r=&j.robots[0];
    r->x_robot=3; r->y_robot=3;
    j.grille[3][3]=DECHET_DETECTE;
    j.typesDechets[3][3]=TYPE_VERRE;
    assert(ramasser_dechet(&j,r) && r->pointsSac==30);
    j.grille[3][4]=DECHET_DETECTE;
    r->batterie=25;
    traiterCommande(&j,'A');
    cycleAutomatique(&j);
    assert(r->batterie==24 && r->y_robot==4);
    for(int k=0;k<40;k++) cycleAutomatique(&j);
    assert(r->nb_collectes==1 && r->batterie==100);
    puts("09 OK  Bonus prioritaire et retour preventif a 25 %");
    int echecs=0;
    for(int graine=0;graine<100;graine++){
        srand(graine);
        initialiserJeu(&j);
        int reperes=j.statistiques.totalDetectes;
        traiterCommande(&j,'A');
        for(int i=0;i<60;i++) {cycleAutomatique(&j);verifier(&j);}
        assert(j.statistiques.totalDeposes==reperes);
        for(int i=0;i<2000 && !gagne(&j);i++){
            if(!j.batterieDrone) traiterCommande(&j,'B');
            traiterCommande(&j,"ZQSD"[rand()%4]);
            cycleAutomatique(&j);
            verifier(&j);
        }
        if(!gagne(&j)) {printf("Echec graine %d\n",graine);echecs++;}
        else {
            int m=j.mouvements;
            traiterCommande(&j,'D');cycleAutomatique(&j);
            assert(j.mouvements==m);
        }
    }
    printf("10   %d/100 parties gagnees, bilan des dechets et collisions controles\n",100-echecs);
    return echecs!=0;
}
