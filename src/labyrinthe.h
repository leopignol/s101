#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include "types.h"

void precalcul_murs(Monde &monde);

void generer_labyrinthe(Monde &monde, size_t nbLignes, size_t nbColonnes);

#endif
