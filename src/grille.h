#ifndef GRILLE_H
#define GRILLE_H

#include "types.h"

void genererGrille(Partie *p);
void placerMalus(Partie *p, int niveau);
void choisirEntreeSortie(Partie *p);
void sauvegarderPartie(Partie *p);
void restaurerPartie(Partie *p);
void masquerCasesLibres(Partie *p, int l, int c);

#endif