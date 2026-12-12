/* interaction.h - Membre H: interaction joueur
 * Transforme un clic souris (en pixels) en action sur la partie.
 * Ne depend d'aucune librairie graphique : la boucle d'evenements
 * (Allegro ou SDL) appelle simplement gererClic(&partie, x, y).
 */
#ifndef INTERACTION_H
#define INTERACTION_H
#include "types.h"
/* ---- Positions a coordonner avec M1 (affichage) ---------------- */
#define GRILLE_X     100   /* coin haut-gauche du damier (pixels) */
#define GRILLE_Y      60
#define TAILLE_CASE   64   /* une case=carre de 64 x 64 pixels  */

#define SWAP_X        20   /* case swap en bas a gauche */
#define SWAP_Y       560

#define BOUTON_L     140   /* largeur et hauteur d'un bouton */
#define BOUTON_H      40
#define BTN_NOUVEAU_X  300
#define BTN_REFAIRE_X  460
#define BTN_TERMINER_X 620
#define BTN_Y          560

/* Ce qu'a fait le clic : utile pour savoir s'il faut redessiner */
typedef enum {
    ACTION_AUCUNE,
    ACTION_REVELER,
    ACTION_SWAP,
    ACTION_NOUVEAU,
    ACTION_REFAIRE,
    ACTION_TERMINER
} Action;

/* Point d'entree unique, appele par la boucle d'evenements */
Action gererClic(Partie *p, int x, int y);

/* Pixels -> ligne/colonne. Retourne 1 si (x,y) est dans le damier. */
int pixelVersCase(int x, int y, int *ligne, int *colonne);

/* Premier clic : reveler. Second clic : echanger avec la case swap. */
Action clicCase(Partie *p, int ligne, int colonne);

/* Teste les 3 boutons. Retourne ACTION_AUCUNE si aucun n'est touche. */
Action clicBouton(Partie *p, int x, int y);

#endif
