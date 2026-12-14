#ifndef TYPES_H
#define TYPES_H

#include "constantes.h"

#include <vector>

typedef std::vector<char> ligne_t;
typedef std::vector<ligne_t> matrice_t;

struct Position2D { // je propose Position2D comme nom pour que ca soit comme Taille2D
  size_t abscisse;
  size_t ordonnee;
};

struct Taille2D { // Taille2D et pas Taille pour éviter de confondre avec size_t (qui n'a qu'une
                  // dimention)
  size_t largeur;
  size_t hauteur;
};

#endif
