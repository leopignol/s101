#ifndef TYPES_H
#define TYPES_H
#include <cstddef>

struct Taille2D { // Taille2D et pas Taille pour éviter de confondre avec size_t (qui n'a qu'une dimention)
  size_t largeur;
  size_t hauteur;
};

#endif