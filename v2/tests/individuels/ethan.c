#include <assert.h>
#include <stdio.h>
#include "affichage.h"
#include "simulation.h"

// M4-12 : on teste le vrai main.c avec une horloge et des touches simulees.
// Ne pas compiler avec les modules affichage.c ou simulation.c.
static unsigned long t = 0;
static int cycles = 0;
static int controles = 0;

void ouvrir(void) {}
unsigned long millisecondes(void) { return t; }
void attendreImage(void) { t += 100; }

char lireCommande(void)
{
    switch (t)
    {
        case 0:    return 'A';  // Demarrage en automatique
        case 400:  return 'P';  // Pause
        case 1200: return 'P';  // Reprise
        case 1600: return 'M';  // Manuel
        case 2100: return 'A';  // Retour en automatique
        case 2400: return 'M';  // Manuel exactement au moment du pas prevu
        case 2600: return 'A';  // Nouveau depart du chronometre
        case 3000: return 'L';  // Fin du test
        default:   return 0;    // Aucune touche
    }
}

// Ces fonctions remplacent le moteur uniquement pendant ce test.
void initialiserJeu(Jeu *j) { *j = (Jeu){0}; }
int gagne(const Jeu *j) { (void)j; return 0; }

int traiterCommande(Jeu *j, char c)
{
    if (c == 'A') j->mode = MODE_AUTOMATIQUE;
    if (c == 'M') j->mode = MODE_MANUEL;
    return 0;
}

// Compter les appels du programme principal sans deplacer de vrai robot.
void cycleAutomatique(Jeu *j)
{
    assert(j->mode == MODE_AUTOMATIQUE);
    assert(t == 300 || t == 1500 || t == 2900);
    cycles++;
}

// A chaque affichage, comparer l'etat observe avec le scenario attendu.
void afficher(const Jeu *j, Ecran e)
{
    int attendu;
    if (t < 300) attendu = 0;
    else if (t < 1500) attendu = 1;
    else if (t < 2900) attendu = 2;
    else attendu = 3;
    assert(cycles == attendu);

    if (t >= 400 && t < 1200) assert(e == PAUSE);
    else assert(e == PARTIE);

    if ((t >= 1600 && t < 2100) || (t >= 2400 && t < 2600))
        assert(j->mode == MODE_MANUEL);
    else
        assert(j->mode == MODE_AUTOMATIQUE);

    const char *etat = "Automatique";
    if (e == PAUSE) etat = "Pause";
    else if (j->mode == MODE_MANUEL) etat = "Manuel";

    printf("%4lu ms | %-11s | Cycles : %d\n", t, etat, cycles);
    controles++;
}

void fermer(void)
{
    // Test de la boucle console : un affichage par touche utile ou cycle.
    assert(t == 3000 && controles == 10 && cycles == 3);
    puts("OK : 10 controles, 3 cycles, pause et changements de mode valides.");
}
