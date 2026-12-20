#ifndef JEU_H
#define JEU_H

#include "types.h"

#include <sys/types.h>

char getch(); // Faudrais faire un fichier exprès pour gérer les input... enfin je pense. Pour le moment j'utilise jeu.h
              // dans ui.cpp (ce qui est pas très propre)

void init_jeu_fichier(char *fichier, Monde &monde);

void init_matrice(Monde &monde);

void couleur_fg(uint8_t code);
void couleur_bg(uint8_t code);

void mouvement(Monde &monde, char direction);

bool dans_cercle(Position2D a, Position2D b, size_t max);

void ppal(Monde &monde);

#endif
