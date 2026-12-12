# Algorithme de génération de la grille

**Fonctions concernées** : `genererGrille`, `choisirEntreeSortie`, `masquerCasesLibres`, `sauvegarderPartie`

## Principe
Remplir la grille de LIGNES × COLONNES cases avec des tuyaux tirés au hasard,
toutes les cases étant cachées (« ? ») au départ, puis choisir l'entrée et la sortie.

## Pseudo-code

```
genererGrille(p) :
    pour l de 0 à LIGNES-1 :
        pour c de 0 à COLONNES-1 :
            p->grille[l][c].type    <- tirage aléatoire parmi {H, V, NE, ES, SW, WN}
            p->grille[l][c].revelee <- 0
            p->grille[l][c].remplie <- 0
    p->swap <- tirage aléatoire parmi {H, V, NE, ES, SW, WN}
    p->etat <- 0
    choisirEntreeSortie(p)
    sauvegarderPartie(p)

choisirEntreeSortie(p) :
    p->entree <- aléatoire dans [0, LIGNES-1]
    p->sortie <- aléatoire dans [0, LIGNES-1]
    p->fluide.ligne   <- p->entree
    p->fluide.colonne <- 0
    p->fluide.dir     <- EST

sauvegarderPartie(p) : p->sauvegarde <- p->grille
restaurerPartie(p)   : p->grille <- p->sauvegarde ; remplie <- 0 partout ; etat <- 0
```