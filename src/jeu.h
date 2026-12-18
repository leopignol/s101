#ifndef JEU_H
#define JEU_H

#include "types.h"

#include <sys/types.h>

char getch(); // Faudrais faire un fichier exprès pour gérer les input... enfin je pense. Pour le moment j'utilise jeu.h dans ui.cpp (ce qui est pas très propre)

void initJeuFichier(char *fichier, Monde &monde);

void initMatrice(Monde &monde);

void couleurFg(uint8_t code);
void couleurBg(uint8_t code);

void mouvement(Monde &monde, char direction);

bool dansCercle(Position2D a, Position2D b, size_t max);

void ppal(Monde &monde);

#endif
