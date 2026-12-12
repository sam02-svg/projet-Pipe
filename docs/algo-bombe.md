# Algorithme de la bombe (malus)

**Fonction concernée** : `placerMalus(Partie *p, int niveau)`

## Principe
Selon le niveau de difficulté, on remplace quelques cases par des malus
(`BOMBE`, `DECHARGE`). L'entrée et la sortie ne doivent jamais être bloquées.

## Pseudo-code

```
placerMalus(p, niveau) :
    nbBombes    <- niveau
    nbDecharges <- niveau
    répéter nbBombes fois :
        faire :
            l <- aléatoire [0, LIGNES-1]
            c <- aléatoire [0, COLONNES-1]
        tant que (case (l, c) est déjà un malus
                  OU (c == 0 ET l == p->entree)
                  OU (c == COLONNES-1 ET l == p->sortie))
        p->grille[l][c].type <- BOMBE
    répéter nbDecharges fois :
        même tirage, avec type <- DECHARGE
```