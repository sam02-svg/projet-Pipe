# Algorithme 3 – Écoulement du fluide (Maram)

ALGORITHME AvancerFluide()
  SI temps écoulé < 5 s OU pause en cours ALORS FIN
  (l, c) ← case voisine dans la direction d du fluide
  SI (l, c) = sortie ALORS victoire ; FIN
  SI (l, c) hors de la grille ALORS échec ; FIN
  case.revelee ← VRAI
  SELON case.type
    tuyau :    SI le tuyau a une ouverture face à d ALORS
                 d ← autre ouverture du tuyau
                 case.remplie ← VRAI
               SINON échec
    décharge : vitesse ← vitesse × 2
    bombe :    DeclencherBombe(l, c, d)
  FIN SELON
FIN