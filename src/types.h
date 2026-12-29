#ifndef TYPES_H
#define TYPES_H

#define LIGNES 7
#define COLONNES 9

typedef enum { H, V, NE, ES, SW, WN, DECHARGE, BOMBE } TypeCase;
typedef enum { NORD, EST, SUD, OUEST } Direction;

typedef struct {
    TypeCase type;
    int revelee; /* 0 = case « ? », 1 = visible */
    int remplie; /* 1 = traversée par le fluide */
} Case;

typedef struct {
    int ligne, colonne;
    Direction dir;
    double vitesse;
    int enPause;
} Fluide;

typedef struct {
    Case grille[LIGNES][COLONNES];
    Case sauvegarde[LIGNES][COLONNES]; /* pour « Refaire » */
    TypeCase swap;
    int entree, sortie; /* numéros de ligne */
    Fluide fluide;
    int etat; /* 0 en cours, 1 victoire, 2 échec */
} Partie;

#endif