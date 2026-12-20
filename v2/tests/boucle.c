// Remplace seulement les entrees-sorties pour tester le vrai main.c.
#include <stdio.h>
#include <assert.h>
#include "affichage.h"
static unsigned long t;
static int nb, attente;
void ouvrir(void) {}
unsigned long millisecondes(void) {return t;}
void attendreImage(void) {t+=100;}
char lireCommande(void)
{
    if(t==0) return 'A';
    if(t==400 || t==1200) return 'P';
    if(t==4000) return 'M';
    if(t==4200) return '2';
    if(t==4400) return 'L';
    return 0;
}
void afficher(const Jeu *j,Ecran e)
{
    if(t==300){assert(j->mouvements==3);nb++;}
    if(t==400){assert(e==PAUSE);attente=j->mouvements;nb++;}
    if(t==1200){assert(e==PARTIE && j->mouvements==attente);nb++;}
    if(t==4000){assert(!j->mode && j->statistiques.totalDeposes>=3);nb++;}
    if(t==4200){assert(j->selection==1);nb++;}
}
void fermer(void) {assert(nb==5); puts("11 OK  main.c : horloge, 3 pas sans saisie, pause, reprise et mode manuel");}
