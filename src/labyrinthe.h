#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include "types.h"

void precalculMurs(Monde &monde);

void genererLabyrinthe(Monde &monde, size_t nbLignes, size_t nbColonnes);

#endif
