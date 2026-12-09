#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include "types.h"

void genererLabyrinthe(matrice_t &labyrinthe, matrice_t &matriceDirection,
                       size_t nbLignes, size_t nbColonnes, Position &posJoueur,
                       Position &posDrapeau);

#endif
