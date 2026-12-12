/* interaction.c - Hanane : interaction joueur
 * Relu par : Samira
 * Usage de l'IA: structure
 */
#include "interaction.h"
#include "grille.h"   /* Andilath : genererGrille, placerMalus, choisirEntreeSortie, restaurerPartie */
#include "fluide.h"   /* Maram : terminerPartie */

/* Vrai si (x,y) est dans le rectangle [rx, rx+l[ x [ry, ry+h[ */
static int dansRectangle(int x, int y, int rx, int ry, int l, int h)
{
    return x >= rx && x < rx + l && y >= ry && y < ry + h;
}

static int estMalus(TypeCase t)
{
    return t == DECHARGE || t == BOMBE;
}

int pixelVersCase(int x, int y, int *ligne, int *colonne)
{
    /* On teste d'abord le rectangle du damier : sinon une division
       d'un nombre negatif donnerait 0 et un clic hors grille
       serait pris pour la case 0. */
    if (!dansRectangle(x, y, GRILLE_X, GRILLE_Y,
                       COLONNES * TAILLE_CASE, LIGNES * TAILLE_CASE))
        return 0;

    *colonne = (x - GRILLE_X) / TAILLE_CASE;
    *ligne   = (y - GRILLE_Y) / TAILLE_CASE;
    return 1;
}

Action clicCase(Partie *p, int ligne, int colonne)
{
    Case *c = &p->grille[ligne][colonne];
    TypeCase temp;

    /* 1er clic : la case est cachee: on la revele
       Un malus revele n'a pas d'effet ici : c'est le fluide
       qui declenche la decharge ou la bombe. */
    if (!c->revelee) {
        c->revelee = 1;
        return ACTION_REVELER;
    }

    /* 2e clic interdit malus immobile ou case deja traversee */
    if (estMalus(c->type) || c->remplie)
        return ACTION_AUCUNE;

    /* 2e clic sur un tuyau libre echange avec la case swap */
    temp    = c->type;
    c->type = p->swap;
    p->swap = temp;
    return ACTION_SWAP;
}

Action clicBouton(Partie *p, int x, int y)
{
    if (dansRectangle(x, y, BTN_NOUVEAU_X, BTN_Y, BOUTON_L, BOUTON_H)) {
        genererGrille(p);          /* nouvelle distribution     */
        placerMalus(p, 1);         /* niveau : a parametrer     */
        choisirEntreeSortie(p);    /* nouvelles entree / sortie */
        p->etat = 0;   /* 0 = en cours (types.h de A) */
        return ACTION_NOUVEAU;
    }
    if (dansRectangle(x, y, BTN_REFAIRE_X, BTN_Y, BOUTON_L, BOUTON_H)) {
        restaurerPartie(p);        /* meme grille, tout remasque */
        p->etat = 0;   /* 0 = en cours (types.h de A) */
        return ACTION_REFAIRE;
    }
    if (dansRectangle(x, y, BTN_TERMINER_X, BTN_Y, BOUTON_L, BOUTON_H)) {
        if (p->etat == 0) {   /* 0 = en cours */
            terminerPartie(p);     /* le fluide va au bout d'un coup */
            return ACTION_TERMINER;
        }
    }
    return ACTION_AUCUNE;
}

Action gererClic(Partie *p, int x, int y)
{
    int ligne, colonne;

    /* Les boutons marchent toujours, meme apres victoire ou echec */
    Action a = clicBouton(p, x, y);
    if (a != ACTION_AUCUNE)
        return a;

    /* Partie finie : le damier ne reagit plus */
    if (p->etat == 1 || p->etat == 2)   /* 1 = victoire, 2 = echec */
        return ACTION_AUCUNE;

    /* Clic sur le damier (autorise aussi pendant les 5 s d'attente
       et pendant la pause apres une bombe : il faut cliquer vite !) */
    if (pixelVersCase(x, y, &ligne, &colonne))
        return clicCase(p, ligne, colonne);

    return ACTION_AUCUNE;   /* clic dans le vide ou sur la case swap */
}
