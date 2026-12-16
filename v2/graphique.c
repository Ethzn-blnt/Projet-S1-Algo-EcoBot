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

char lireCommande(void)
{
    if (WindowShouldClose()) return 'L';
    int touche = GetCharPressed();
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

            int milieuX = x + TAILLE/2;
            int milieuY = y + TAILLE/2;
            switch (jeu->grille[ligne][colonne])
            {
                case OBSTACLE: arbre(milieuX, milieuY); break;
                case STATION: station(milieuX, milieuY); break;
                case CENTRE_COLLECTE: centre(milieuX, milieuY); break;
            }
        }
    }

    // Le drone est dessine en dernier. Il ne remplace aucune case.
    int px = GX + jeu->x_drone * TAILLE;
    int py = GY + jeu->y_drone * TAILLE;
    DrawRectangle(px, py, TAILLE, TAILLE, (Color){158, 233, 239, 255});
    drone(px + TAILLE/2, py + TAILLE/2);
}

static void dessinerPanneau(const Jeu *jeu)
{
    DrawRectangle(920, 68, 270, 560, panneau);
    DrawText("POSITION DU DRONE", 942, 96, 20, menthe);
    DrawText(TextFormat("X  %02d", jeu->x_drone), 942, 134, 32, ciel);
    DrawText(TextFormat("Y  %02d", jeu->y_drone), 1062, 134, 32, ciel);
    DrawLine(942, 190, 1168, 190, menthe);
    DrawText("LEGENDE", 942, 216, 20, menthe);
    drone(961, 278);
    DrawText("Drone", 998, 268, 20, creme);
    arbre(961, 338);
    DrawText("Arbre", 998, 328, 20, creme);
    station(961, 398);
    DrawText("Recharge", 998, 388, 20, creme);
    centre(961, 458);
    DrawText("Collecte", 998, 448, 20, creme);
    DrawLine(942, 505, 1168, 505, menthe);
    DrawText("TAILLE DE LA GRILLE", 942, 530, 20, menthe);
    DrawText(TextFormat("%d x %d", COLONNES, LIGNES), 942, 564, 32, citron);
}

void afficher(const Jeu *jeu, Ecran ecran)
{
    BeginDrawing();
    ClearBackground(nuit);
    arbre(38, 34);
    DrawText("EcoBots", 66, 16, 36, citron);
    DrawText("RESERVE NATURELLE", 235, 26, 20, creme);
    if (ecran == MENU) DrawText("M  Manuel     A  Automatique", 870, 26, 20, citron);
    if (ecran == PAUSE) DrawText("PAUSE", 1100, 26, 20, or);
    if (ecran == VICTOIRE) DrawText("VICTOIRE", 1070, 26, 20, citron);
    dessinerGrille(jeu);
    dessinerPanneau(jeu);
    DrawText(jeu->message, 20, 659, 20, creme);
    DrawText("L   Quitter", 1070, 659, 20, menthe);
    EndDrawing();
}
