
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

// Afficher la grille de la reserve
void afficherGrille(int lignes, int colonnes,
                    char grille[lignes][colonnes]);

// Afficher les commandes disponibles
void afficherCommandes(void);

// Afficher un message d'erreur
void afficherErreur(const char *message);

// Lire une commande clavier
char lireCommande(void);

#endif
