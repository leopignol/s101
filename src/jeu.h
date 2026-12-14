#ifndef JEU_H
#define JEU_H

#include "types.h"

#include <sys/types.h>

char getch();

void initJeuFichier(char *fichier, matrice_t &matrice, matrice_t &matriceDirection, Position2D &posJoueur,
                    Position2D &posDrapeau);

void initMatrice(matrice_t &matrice, matrice_t &matriceDirection, Position2D &posJoueur, Position2D &posDrapeau);

void couleurFg(uint8_t code);
void couleurBg(uint8_t code);

void coupJeton(matrice_t &matrix, char direction, Position2D &position, ushort &moveCount);

void ppal(matrice_t &matrice, matrice_t &matriceDirection, Position2D &posJoueur, Position2D &posDrapeau,
          ushort nbCoups);

#endif
