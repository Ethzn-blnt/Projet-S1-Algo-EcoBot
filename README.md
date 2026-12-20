# EcoBots – Projet d'algorithmique et de programmation structurée

ECE Paris – ING1 – Semestre 1 – 2026/2027
Groupe 09

## Membres du projet

- Mathéo Addario – Gestion des robots de collecte
- Ambroise Saint Fort Ichon – Gestion du drone
- Jenushanth Jegasothy – Gestion de la réserve
- Ethan Blinet – Interface, programme principal et intégration

## Présentation

EcoBots est une simulation de nettoyage d'une réserve naturelle
développée en langage C.

Le joueur pilote un drone afin de détecter les déchets présents
dans la réserve. Trois robots terrestres peuvent ensuite les
collecter et les transporter jusqu'au centre de collecte.

L'objectif est de déposer au minimum 15 déchets.

## Organisation du dépôt

Les fichiers présents à la racine correspondent au développement
initial du projet.

Le dossier v2 contient la version finale du programme.

## Fonctionnalités

- Réserve de 14 × 22 cases
- Génération aléatoire des obstacles et des déchets
- Pilotage manuel du drone et des robots
- Trois robots autonomes
- Recherche du plus court chemin par BFS
- Gestion des batteries et des stations de recharge
- Zones prioritaires et système de score
- Brouillard d'exploration
- Interface console et graphique Raylib

## Environnement de développement

- Windows 64 bits
- Langage C11
- GCC MinGW-w64
- Bibliothèque Raylib

## Compilation

Ouvrir le dossier v2 et exécuter compiler.bat.

Deux exécutables sont générés.

- EcoBots_console.exe
- EcoBots_2D.exe

Pour utiliser la version graphique, placer la bibliothèque
raylib.dll compatible dans le même dossier que EcoBots_2D.exe.

## Commandes

| Touche | Fonction |
|---|---|
| ZQSD ou flèches | Déplacement |
| T | Sélection du drone |
| 1, 2, 3 | Sélection d'un robot |
| A | Activation des robots autonomes |
| M | Mode manuel |
| P | Pause et reprise |
| B | Secours en cas de batterie vide |
| L | Quitter |

## Tests

Exécuter tester.bat pour lancer les tests collectifs.

Les tests comprennent notamment une campagne de 100 simulations
automatiques ainsi que la vérification des interactions entre
les différents modules.

Le script captures.bat permet de générer des illustrations
reproductibles de l'interface graphique.

## Historique du développement

Le projet a été développé à l'aide de branches individuelles,
d'une branche d'intégration et d'une branche de validation.

Les Pull Requests permettent de suivre les différentes étapes
du développement et les contributions de chaque membre. 
