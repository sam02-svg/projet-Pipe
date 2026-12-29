#ifndef FLUIDE_H
#define FLUIDE_H
#include "types.h"

void avancerFluide(Partie *p);
int  caseVoisine(Partie *p, int *l, int *c);
int  estConnecte(TypeCase t, Direction entree);
void appliquerDecharge(Partie *p);
void declencherBombe(Partie *p, int l, int c);
void terminerPartie(Partie *p);

#endif
