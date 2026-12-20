#include <stdlib.h>
#include <time.h>
#include "simulation.h"
#include "affichage.h"

int main(void)
{
    // Initialisation du hasard
    srand((unsigned)time(NULL));

    // Initialisation du jeu
    Jeu jeu;
    initialiserJeu(&jeu);

    // Ouverture de l'interface
    ouvrir();

    Ecran ecran = MENU;

    unsigned long dernierPas = millisecondes();

    int actualiser = 1;

    while (1)
    {
        // Lecture du clavier
        char c = lireCommande();

        if (c == 'L')
        {
            break;
        }

        unsigned long maintenant = millisecondes();

        if (c != 0)
        {
            actualiser = 1;
        }

        // Gestion du menu et de la victoire
        if (ecran == MENU || ecran == VICTOIRE)
        {
            if (c == 'A' || c == 'M' || c == '\r')
            {
                if (ecran == VICTOIRE)
                {
                    initialiserJeu(&jeu);
                }

                if (c == 'A')
                {
                    traiterCommande(&jeu, 'A');
                }
                else
                {
                    traiterCommande(&jeu, 'M');
                }

                ecran = PARTIE;
                dernierPas = maintenant;
            }
        }

        // Gestion de la pause
        else if (c == 'P')
        {
            if (ecran == PAUSE)
            {
                ecran = PARTIE;
            }
            else
            {
                ecran = PAUSE;
            }

            dernierPas = maintenant;
        }

        // Gestion de la partie
        else if (ecran == PARTIE)
        {
            int ancienMode = jeu.mode;

            if (c != 0)
            {
                traiterCommande(&jeu, c);
            }

            if (ancienMode != jeu.mode)
            {
                dernierPas = maintenant;
            }

            // Deplacement automatique des robots
            if (jeu.mode == MODE_AUTOMATIQUE &&
                maintenant - dernierPas >= PERIODE_MS)
            {
                cycleAutomatique(&jeu);

                dernierPas = maintenant;

                actualiser = 1;
            }

            // Verification de la victoire
            if (gagne(&jeu))
            {
                ecran = VICTOIRE;
            }
        }

#ifdef VERSION_2D
        actualiser = 1;
#endif

        // Actualisation de l'affichage
        if (actualiser == 1)
        {
            afficher(&jeu, ecran);
        }

        actualiser = 0;

        attendreImage();
    }

    fermer();

    return 0;
}