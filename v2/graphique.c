#include <stdlib.h>
#include "simulation.h"
#include <ctype.h>
#include "raylib.h"
#include "affichage.h"

// M4-14 : une case de la matrice occupe 40 x 40 pixels.
#define TAILLE 40
#define GX 20
#define GY 68
#define LARGEUR 1210
#define HAUTEUR 708

static const Color nuit = {13, 43, 41, 255};
static const Color panneau = {24, 65, 58, 255};
static const Color creme = {244, 249, 226, 255};
static const Color menthe = {170, 212, 185, 255};
static const Color citron = {212, 244, 121, 255};
static const Color ciel = {91, 214, 247, 255};
static const Color or = {255, 190, 73, 255};

void ouvrir(void)
{
    InitWindow(LARGEUR, HAUTEUR, "EcoBots - Reserve naturelle");
    SetTargetFPS(60);
}

void fermer(void)
{
    CloseWindow();
}

unsigned long millisecondes(void)
{
    return (unsigned long)(GetTime() * 1000);
}

void attendreImage(void)
{
    // EndDrawing gere deja l'attente entre deux images.
}

// M4-18 : le dernier ecran dessine indique quels boutons sont actifs.
// Les memes rectangles servent au dessin et au test du clic.
static Ecran ecranAffiche = MENU;
static const Rectangle manuel = {305, 462, 286, 58};
static const Rectangle automatique = {619, 462, 286, 58};
static const Rectangle reprendre = {457, 462, 296, 58};
static const Rectangle quitter = {500, 537, 210, 40};
static const Rectangle quitterJeu = {1058, 663, 132, 40};
static const Rectangle pauseJeu = {848, 14, 132, 40};

static char commandeSouris(Ecran ecran, Vector2 souris)
{
    if (ecran == PARTIE)
    {
        if (CheckCollisionPointRec(souris, pauseJeu)) return 'P';
        if (CheckCollisionPointRec(souris, quitterJeu)) return 'L';
        return 0;
    }

    if (CheckCollisionPointRec(souris, quitter)) return 'L';
    if (ecran == PAUSE)
    {
        if (CheckCollisionPointRec(souris, reprendre)) return 'P';
        return 0;
    }

    if (CheckCollisionPointRec(souris, manuel)) return 'M';
    if (CheckCollisionPointRec(souris, automatique)) return 'A';
    return 0;
}

char lireCommande(void)
{
    if (WindowShouldClose()) return 'L';
    int touche = GetCharPressed();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        char commande = commandeSouris(ecranAffiche, GetMousePosition());
        if (commande != 0) return commande;
    }
    if (IsKeyPressed(KEY_UP)) return HAUT;
    if (IsKeyPressed(KEY_DOWN)) return BAS;
    if (IsKeyPressed(KEY_LEFT)) return GAUCHE;
    if (IsKeyPressed(KEY_RIGHT)) return DROITE;
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) return '\r';
    if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) return '1';
    if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) return '2';
    if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) return '3';
    if (touche > 0 && touche < 128) return (char)toupper(touche);
    return 0;
}

// x et y sont ici les coordonnees du centre du dessin, en pixels.
static void arbre(int x, int y)
{
    DrawEllipse(x, y+12, 14, 4, (Color){97, 157, 98, 255});
    DrawRectangle(x-3, y+6, 6, 9, BROWN);
    DrawTriangle((Vector2){x,y-13}, (Vector2){x-15,y+10},
                 (Vector2){x+15,y+10}, (Color){24, 94, 68, 255});
    DrawTriangle((Vector2){x,y-17}, (Vector2){x-12,y+3},
                 (Vector2){x+12,y+3}, (Color){46, 141, 80, 255});
    DrawTriangle((Vector2){x,y-17}, (Vector2){x-8,y-5},
                 (Vector2){x+8,y-5}, (Color){85, 177, 94, 255});
}

static void station(int x, int y)
{
    DrawCircle(x, y, 16, nuit);
    DrawCircle(x, y, 13, or);
    DrawRectangle(x-2, y-8, 4, 16, nuit);
    DrawRectangle(x-8, y-2, 16, 4, nuit);
}

static void centre(int x, int y)
{
    DrawRectangle(x-15, y-10, 30, 24, nuit);
    DrawTriangle((Vector2){x,y-17}, (Vector2){x-18,y-6},
                 (Vector2){x+18,y-6}, (Color){232, 98, 60, 255});
    DrawRectangle(x-9, y-3, 18, 17, creme);
    DrawText("C", x-5, y-2, 16, nuit);
}

static void drone(int x, int y)
{
    for (int a = -1; a <= 1; a += 2)
    {
        for (int b = -1; b <= 1; b += 2)
        {
            int u = x + a*11;
            int v = y + b*11;
            DrawLineEx((Vector2){x,y}, (Vector2){u,v}, 4, nuit);
            DrawCircle(u, v, 7, nuit);
            DrawCircle(u, v, 5, ciel);
            DrawCircle(u, v, 2, nuit);
        }
    }
    DrawRectangle(x-7, y-10, 14, 20, nuit);
    DrawRectangle(x-5, y-8, 10, 16, ciel);
    DrawCircle(x, y-4, 3, WHITE);
}

// M4-15 : la forme et la couleur permettent de distinguer les dechets.
static void dechet(int x, int y, t_type_dechet type)
{
    if (type == TYPE_PAPIER)
    {
        DrawRectangle(x-11,y-13,22,26,nuit);
        DrawRectangle(x-9,y-11,18,22,creme);
        for (int i = -6; i <= 6; i += 6)
            DrawRectangle(x-6,y+i,12,2,nuit);
    }
    else if (type == TYPE_PLASTIQUE || type == TYPE_VERRE)
    {
        Color couleur = ciel;
        int largeur = 9;
        if (type == TYPE_VERRE)
        {
            couleur = (Color){38,186,118,255};
            largeur = 7;
        }
        DrawRectangle(x-5,y-15,10,12,nuit);
        DrawRectangle(x-3,y-12,6,9,couleur);
        DrawRectangle(x-largeur,y-6,2*largeur,20,nuit);
        DrawRectangle(x-largeur+2,y-4,2*largeur-4,16,couleur);
        if (type == TYPE_PLASTIQUE) DrawRectangle(x-7,y,14,7,WHITE);
        else DrawRectangle(x-3,y-2,2,10,creme);
    }
}

static void dessinerRobots(const Jeu *jeu)
{
    Color teintes[MAX_ROBOTS] = {or, {255,135,121,255}, {188,162,255,255}};
    int auCentre = 0;
    for (int i = 0; i < MAX_ROBOTS; i++)
    {
        const Robot *r = &jeu->robots[i];
        if (r->id == 0) continue; // Emplacement inutilise dans le test M4-14.
        if (r->x_robot == CX && r->y_robot == CY)
        {
            // Les robots au depot sont groupes sous le symbole du centre.
            DrawCircle(GX + CX*TAILLE + 10 + 10*i, GY + CY*TAILLE + 35, 5, nuit);
            DrawCircle(GX + CX*TAILLE + 10 + 10*i, GY + CY*TAILLE + 35, 3, teintes[i]);
            auCentre++;
            continue;
        }
        int x = GX + r->x_robot * TAILLE + TAILLE/2;
        int y = GY + r->y_robot * TAILLE + TAILLE/2;
        if (jeu->selection == i) DrawRectangleLinesEx((Rectangle){x-20,y-20,40,40},3,nuit);
        DrawRectangle(x-17,y-9,34,21,nuit);
        DrawRectangle(x-12,y-14,24,29,nuit);
        DrawRectangle(x-10,y-12,20,25,teintes[i]);
        DrawRectangle(x-8,y-10,16,5,nuit);
        DrawText(TextFormat("%d",r->id),x-5,y-5,18,nuit);
    }
    DrawText(TextFormat("Au centre : %d / %d",auCentre,MAX_ROBOTS),600,25,20,citron);
}

static void dessinerGrille(const Jeu *jeu)
{
    for (int ligne = 0; ligne < LIGNES; ligne++)
    {
        for (int colonne = 0; colonne < COLONNES; colonne++)
        {
            // Conversion des indices de la grille en pixels.
            int x = GX + colonne * TAILLE;
            int y = GY + ligne * TAILLE;
            Color herbe = {198, 226, 154, 255};
            if ((ligne + colonne) % 2 == 0) herbe = (Color){185, 218, 144, 255};
            DrawRectangle(x, y, TAILLE, TAILLE, herbe);

            // M4-16 : le brouillard assombrit le sol, les reperes restent visibles.
            if (!jeu->explore[ligne][colonne])
                DrawRectangle(x,y,TAILLE,TAILLE,(Color){16,56,61,134});

            // La distance vaut au plus une case sur chaque axe, diagonales incluses.
            if (abs(colonne - jeu->x_drone) <= 1 && abs(ligne - jeu->y_drone) <= 1)
            {
                DrawRectangle(x,y,TAILLE,TAILLE,(Color){114,218,250,220});
                DrawRectangleLines(x,y,TAILLE,TAILLE,(Color){43,138,169,255});
            }

            // Les coins dores restent visibles meme pendant le scan.
            if (prioritaire(colonne,ligne))
            {
                DrawRectangle(x+2,y+2,12,4,or);
                DrawRectangle(x+2,y+2,4,12,or);
            }

            int milieuX = x + TAILLE/2;
            int milieuY = y + TAILLE/2;
            switch (jeu->grille[ligne][colonne])
            {
                case DECHET_DETECTE:
                    dechet(milieuX, milieuY, jeu->typesDechets[ligne][colonne]);
                    break;
                case OBSTACLE: arbre(milieuX, milieuY); break;
                case STATION: station(milieuX, milieuY); break;
                case CENTRE_COLLECTE: centre(milieuX, milieuY); break;
            }
        }
    }

    dessinerRobots(jeu);
    // Le drone est dessine en dernier. Il ne remplace aucune case.
    int px = GX + jeu->x_drone * TAILLE;
    int py = GY + jeu->y_drone * TAILLE;
    DrawRectangle(px, py, TAILLE, TAILLE, (Color){158, 233, 239, 255});
    drone(px + TAILLE/2, py + TAILLE/2);
}

static void dessinerLegende(const Jeu *jeu)
{
    DrawRectangle(920, 68, 270, 560, panneau);
    DrawText("POSITION DU DRONE", 942, 96, 20, menthe);
    DrawText(TextFormat("X  %02d", jeu->x_drone), 942, 134, 32, ciel);
    DrawText(TextFormat("Y  %02d", jeu->y_drone), 1062, 134, 32, ciel);
    DrawLine(942, 190, 1168, 190, menthe);
    DrawText("DECHETS DETECTES", 942, 212, 20, menthe);
    dechet(961, 263, TYPE_PLASTIQUE);
    DrawText("Plastique", 998, 253, 20, creme);
    dechet(961, 309, TYPE_PAPIER);
    DrawText("Papier", 998, 299, 20, creme);
    dechet(961, 355, TYPE_VERRE);
    DrawText("Verre", 998, 345, 20, creme);
    DrawLine(942, 390, 1168, 390, menthe);
    DrawText("RESERVE", 942, 410, 20, menthe);
    drone(961, 464);
    DrawText("Drone", 998, 454, 20, creme);
    arbre(961, 506);
    DrawText("Arbre", 998, 496, 20, creme);
    station(961, 548);
    DrawText("Recharge", 998, 538, 20, creme);
    centre(961, 590);
    DrawText("Collecte", 998, 580, 20, creme);
}

// M4-17 : meme code couleur que dans la console.
static void jaugeBatterie(int y, int energie)
{
    int pourcent = energie * 100 / ENERGIE;
    Color couleur = (Color){126, 234, 151, 255};
    if (pourcent <= 20) couleur = (Color){255, 128, 113, 255};
    else if (pourcent <= 50) couleur = or;

    // Le fond reste visible meme quand la batterie est vide.
    int largeur = 226 * pourcent / 100;
    DrawRectangle(942, y+28, 226, 10, nuit);
    DrawRectangle(942, y+28, largeur, 10, couleur);
    const char *texte = TextFormat("%d%%", pourcent);
    DrawText(texte, 1168 - MeasureText(texte,20), y, 20, couleur);
}

static void dessinerPanneau(const Jeu *jeu)
{
    // Maintenir H pour consulter les symboles de la version precedente.
    if (IsKeyDown(KEY_H))
    {
        dessinerLegende(jeu);
        return;
    }
    const t_statistiques *s = &jeu->statistiques;
    DrawRectangle(920, 68, 270, 560, panneau);
    DrawText("SCORE", 942, 89, 20, menthe);
    const char *score = TextFormat("%d pts", jeu->score);
    DrawText(score, 1168 - MeasureText(score,28), 83, 28, citron);

    // L'objectif progresse au depot, pas au ramassage.
    DrawText("Deposes", 942, 129, 20, creme);
    const char *depot = TextFormat("%d / %d", s->totalDeposes, OBJECTIF);
    DrawText(depot, 1168 - MeasureText(depot,20), 129, 20, creme);
    int progression = 226 * s->totalDeposes / OBJECTIF;
    if (progression > 226) progression = 226;
    DrawRectangle(942, 157, 226, 10, nuit);
    DrawRectangle(942, 157, progression, 10, citron);
    DrawText(TextFormat("Ramasses : %d", s->totalRamasses),942,181,20,menthe);
    DrawLine(942,215,1168,215,menthe);

    if (jeu->selection == -1) DrawRectangle(926,234,5,39,ciel);
    DrawText("Drone", 942, 234, 20, ciel);
    jaugeBatterie(234, jeu->batterieDrone);
    DrawText(TextFormat("X %02d    Y %02d", jeu->x_drone, jeu->y_drone),942,283,18,menthe);

    for (int i = 0; i < MAX_ROBOTS; i++)
    {
        const Robot *r = &jeu->robots[i];
        if (r->id == 0) continue;
        int y = 321 + i * 87;
        if (jeu->selection == i) DrawRectangle(926,y,5,39,citron);
        DrawText(TextFormat("Robot %d", r->id),942,y,20,creme);
        jaugeBatterie(y, r->batterie);

        // Une case coloree par dechet transporte.
        int capacite = r->capacite_max;
        if (capacite == 0) capacite = CAPACITE_MAX;
        Color sac = menthe;
        if (r->nb_dechets == capacite) sac = or;
        DrawText(TextFormat("Sac %d/%d",r->nb_dechets,capacite),942,y+48,18,sac);
        for (int k = 0; k < capacite; k++)
        {
            Color fond = nuit;
            if (k < r->nb_dechets) fond = sac;
            DrawRectangle(1068 + k*20, y+51, 16, 11, fond);
        }
    }
    DrawText("H  Maintenir : legende", 942,592,18,menthe);
}

// M4-18 : centrer chaque texte par rapport au milieu de la fenetre.
static void centrer(const char *texte, int y, int taille, Color couleur)
{
    int x = (LARGEUR - MeasureText(texte, taille)) / 2;
    DrawText(texte, x, y, taille, couleur);
}

static void bouton(Rectangle zone, const char *texte, Color fond)
{
    if (CheckCollisionPointRec(GetMousePosition(), zone)) fond = creme;
    DrawRectangleRec(zone, fond);
    int x = zone.x + (zone.width - MeasureText(texte, 20)) / 2;
    int y = zone.y + (zone.height - 20) / 2;
    DrawText(texte, x, y, 20, nuit);
}

// Le bandeau de la reserve utilise les formes simples de la grille.
static void paysage(void)
{
    DrawRectangleGradientV(225, 96, 760, 202, nuit, (Color){61,136,109,255});
    DrawCircle(868, 251, 46, or);
    for (int i = 0; i < 36; i++)
    {
        int x = 245 + 20*i;
        int hauteur = 23 + (i*37)%44;
        DrawTriangle((Vector2){x+10,298-hauteur}, (Vector2){x-14,298},
                     (Vector2){x+34,298}, panneau);
    }
    for (int i = 0; i < 23; i++)
        arbre(242 + i*33, 289 - (i*13)%22);
    DrawRectangle(225, 298, 760, 302, panneau);
    drone(320, 190);
    centre(605, 282);
}

static void dessinerEcran(const Jeu *jeu, Ecran ecran)
{
    // La carte reste visible sous un voile sombre.
    DrawRectangle(0, 0, LARGEUR, HAUTEUR, (Color){4,23,24,195});
    DrawRectangle(219, 90, 772, 516, nuit);
    paysage();
    DrawRectangleLinesEx((Rectangle){225,96,760,504}, 2, menthe);

    if (ecran == MENU)
    {
        centrer("RÉSERVE NATURELLE", 127, 20, creme);
        centrer("EcoBots", 161, 80, citron);
        centrer(TextFormat("Déposez %d déchets au centre", OBJECTIF), 323, 30, creme);
        centrer("Le drone repère les déchets. Les robots les rapportent.", 374, 20, menthe);
        centrer("En automatique, vous gardez le contrôle du drone.", 405, 20, ciel);
    }
    else if (ecran == PAUSE)
    {
        centrer("ECOBOTS", 130, 20, creme);
        centrer("Pause", 165, 70, or);
        centrer(TextFormat("%d / %d déposés     %d points",
                jeu->statistiques.totalDeposes, OBJECTIF, jeu->score), 320, 28, creme);
        centrer("Flèches ou ZQSD : déplacer      T : drone      1, 2, 3 : robots", 369, 20, menthe);
        centrer("M : manuel      A : automatique      H : légende      B : secours", 405, 20, menthe);
    }
    else if (ecran == VICTOIRE)
    {
        centrer("ECOBOTS", 130, 20, creme);
        centrer("Mission accomplie !", 174, 48, citron);
        centrer(TextFormat("%d points", jeu->score), 318, 36, or);
        centrer(TextFormat("%d déchets déposés     %d ramassés     %d déplacements",
                jeu->statistiques.totalDeposes, jeu->statistiques.totalRamasses,
                jeu->mouvements), 370, 20, creme);
        centrer("Choisissez un mode pour rejouer", 412, 20, menthe);
    }

    if (ecran == PAUSE)
        bouton(reprendre, "P   Reprendre", citron);
    else
    {
        bouton(manuel, "M   Manuel", citron);
        bouton(automatique, "A   Automatique", ciel);
    }
    bouton(quitter, "L   Quitter", menthe);
}

void afficher(const Jeu *jeu, Ecran ecran)
{
    ecranAffiche = ecran;
    BeginDrawing();
    ClearBackground(nuit);
    arbre(38, 34);
    DrawText("EcoBots", 66, 16, 36, citron);
    DrawText("RÉSERVE NATURELLE", 235, 26, 20, creme);
    if (ecran == PARTIE)
    {
        bouton(pauseJeu, "P  Pause", menthe);
        if (jeu->mode == MODE_AUTOMATIQUE) DrawText("AUTOMATIQUE", 1030,25,20,ciel);
        else DrawText("MANUEL", 1100,25,20,ciel);
    }
    dessinerGrille(jeu);
    dessinerPanneau(jeu);
    DrawText("Scan", 20, 640, 20, ciel);
    DrawText("Coin dore : zone prioritaire", 110, 640, 20, or);
    DrawText("Sol sombre : non explore", 455, 640, 20, menthe);
    int nb = 0;
    for (int y = 0; y < LIGNES; y++)
        for (int x = 0; x < COLONNES; x++)
            if (jeu->explore[y][x]) nb++;
    DrawText(TextFormat("Explore : %d / %d",nb,LIGNES*COLONNES),925,640,20,citron);
    // Le moteur choisit le message. L'interface ajuste sa taille.
    int taille = 20;
    while (taille > 10 && MeasureText(jeu->message,taille) > 1020) taille--;
    DrawText(jeu->message, 20, 675, taille, creme);
    if (ecran == PARTIE) bouton(quitterJeu, "L  Quitter", menthe);
    if (ecran != PARTIE) dessinerEcran(jeu, ecran);
    EndDrawing();
}