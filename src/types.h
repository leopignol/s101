#ifndef TYPES_H
#define TYPES_H

#include "constantes.h"

#include <vector>

typedef std::vector<char> ligne_t;
typedef std::vector<ligne_t> matrice_t;

struct Position {
  size_t abscisse;
  size_t ordonnee;
};

#endif
