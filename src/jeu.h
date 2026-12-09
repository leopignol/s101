#ifndef JEU_H
#define JEU_H

#include "types.h"

#include <sys/types.h>

char getch();

void initMatrice(matrice_t &matrice, matrice_t &matriceDirection,
                 Position &posJoueur, Position &posDrapeau);

void couleurFg(uint8_t code);
void couleurBg(uint8_t code);

void coupJeton(matrice_t &matrix, char direction, Position &position,
               ushort &moveCount);

void ppal(matrice_t &matrice, matrice_t &matriceDirection, Position &posJoueur,
          Position &posDrapeau, ushort nbCoups);

#endif
