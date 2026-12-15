#ifndef JEU_H
#define JEU_H

#include "types.h"

#include <sys/types.h>

char getch();

void initJeuFichier(char *fichier, Monde &monde);

void initMatrice(Monde &monde);

void couleurFg(uint8_t code);
void couleurBg(uint8_t code);

void coupJeton(matrice_t &matrix, char direction, Position2D &position, ushort &moveCount);

void ppal(Monde &monde);

#endif
