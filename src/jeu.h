#ifndef JEU_H
#define JEU_H

#include "types.h"

#include <sys/types.h>

char getch();

void initJeuFichier(char *fichier, Monde &monde);

void initMatrice(Monde &monde);

void couleurFg(uint8_t code);
void couleurBg(uint8_t code);

void mouvement(Monde &monde, char direction);

bool dansCercle(Position2D a, Position2D b, size_t max);

void ppal(Monde &monde);

#endif
