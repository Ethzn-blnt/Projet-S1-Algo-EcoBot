#include <assert.h>
#include <stdio.h>
#include "affichage.h"
#include "simulation.h"

// Horloge et entrees simulees. Le vrai main.c est le seul programme principal.
static unsigned long t;
static int cycles,controles;
void ouvrir(void) {}
unsigned long millisecondes(void) {return t;}
void attendreImage(void) {t+=100;}
char lireCommande(void)
{
    if(t==0) return 'A';
    if(t==400 || t==1200) return 'P';
    if(t==1600) return 'M';
    if(t==2100) return 'L';
    return 0;
}
void initialiserJeu(Jeu *j) { *j=(Jeu){0}; }
int traiterCommande(Jeu *j,char c)
{
    if(c=='A')j->mode=MODE_AUTOMATIQUE;
    if(c=='M')j->mode=MODE_MANUEL;
    return 0;
}
void cycleAutomatique(Jeu *j) { assert(j->mode); cycles++; }
int gagne(const Jeu *j) { (void)j; return 0; }
void afficher(const Jeu *j,Ecran e)
{
    if(t==300){ assert(e==PARTIE && cycles==1);controles++; }
    if(t==400){ assert(e==PAUSE && cycles==1);controles++; }
    if(t==1200){ assert(e==PARTIE && cycles==1);controles++; }
    if(t==1500){ assert(cycles==2);controles++; }
    if(t==1600){ assert(!j->mode && cycles==2);controles++; }
}
void fermer(void)
{
    assert(controles==5 && cycles==2);
    puts("OK Boucle : pas autonome, pause, reprise, mode manuel et arret");
}
