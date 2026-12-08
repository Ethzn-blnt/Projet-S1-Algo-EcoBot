
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

// Affichage simple de la grille
void afficherGrille(int lignes, int colonnes,
                    char grille[lignes][colonnes]);

// Affichage avec les positions du drone et du robot
void afficherGrilleAvecEngins(
    int lignes,
    int colonnes,
    char terrain[lignes][colonnes],
    int ligneDrone,
    int colonneDrone,
    int ligneRobot,
    int colonneRobot
);

// Afficher les commandes disponibles
void afficherCommandes(void);

// Afficher un message d'erreur
void afficherErreur(const char *message);

// Lire une commande clavier
char lireCommande(void);


void afficherGrilleAvecDechets(
    int lignes,
    int colonnes,
    const char terrain[lignes][colonnes],
    const int etatDechets[lignes][colonnes],
    int ligneDrone,
    int colonneDrone,
    int ligneRobot,
    int colonneRobot
);


void afficherInformations(
    char enginSelectionne,
    int chargementRobot,
    int totalDepose
);

void afficherLegende(void);


#endif
