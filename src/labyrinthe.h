#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include "types.h"

void precalculMurs(matrice_t &labyrinthe, matrice_t &murs);

void genererLabyrinthe(matrice_t &labyrinthe, matrice_t &matriceDirection, size_t nbLignes, size_t nbColonnes,
                       Position2D &posJoueur, Position2D &posDrapeau);

#endif
