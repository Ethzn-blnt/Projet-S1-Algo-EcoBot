#include <assert.h>
#include <stdio.h>
#include "affichage.h"

// M4-19 : utiliser main.c et la partie courte de test_ecrans.c.
// Seuls le clavier, l'horloge et l'affichage sont simules ici.
// -DVERSION_2D demande au main un affichage a chaque tour de boucle.
static int tour = 0;
static int controles = 0;

void ouvrir(void) {}
unsigned long millisecondes(void) { return (unsigned long)tour * PERIODE_MS; }
void attendreImage(void) { tour++; }

char lireCommande(void)
{
    switch (tour)
    {
        case 1: return 'M';
        case 2: return DROITE;
        case 3: return 'P';
        case 4: return DROITE;  // Ignoree car la partie est en pause.
        case 5: return 'P';
        case 6: case 7: case 8: case 9: return DROITE;
        case 10: return 'A';   // Rejouer en mode automatique.
        case 16: return '\r';  // Rejouer en mode manuel.
        default: return tour >= 17 ? 'L' : 0;
    }
}

void afficher(const Jeu *jeu, Ecran ecran)
{
    Ecran attendu = PARTIE;
    if (tour == 0) attendu = MENU;
    if (tour == 3 || tour == 4) attendu = PAUSE;
    if (tour == 9 || tour == 15) attendu = VICTOIRE;
    assert(ecran == attendu);

    if (tour >= 10 && tour <= 15) assert(jeu->mode == MODE_AUTOMATIQUE);
    else assert(jeu->mode == MODE_MANUEL);

    // Les deux parties commencent a 14 depots, avec 5 pas a faire.
    int pas = 0;
    if (tour >= 2 && tour <= 5) pas = 1;
    if (tour >= 6 && tour <= 9) pas = tour - 4;
    if (tour >= 10 && tour <= 15) pas = tour - 10;
    assert(jeu->robots[0].x_robot == CX - 5 + pas);
    assert(jeu->mouvements == 95 + pas);
    if (attendu == VICTOIRE)
    {
        assert(jeu->statistiques.totalDeposes == OBJECTIF);
        assert(jeu->score == 225 && jeu->robots[0].nb_dechets == 0);
    }
    else
    {
        assert(jeu->statistiques.totalDeposes == OBJECTIF - 1);
        assert(jeu->score == 210 && jeu->robots[0].nb_dechets == 1);
    }
    controles++;
}

void fermer(void)
{
    assert(controles == 17 && tour == 17);
    puts("OK : 17 etats verifies, pause, 2 victoires et 2 redemarrages.");
}
