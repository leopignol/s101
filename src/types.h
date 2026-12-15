#ifndef TYPES_H
#define TYPES_H

#include "constantes.h"

#include <string>
#include <vector>

typedef std::vector<char> ligne_t;
typedef std::vector<ligne_t> matrice_t;
typedef std::vector<std::vector<bool>> matrice_bool_t;

struct Position2D {
  size_t abscisse;
  size_t ordonnee;
};

struct Taille2D {
  size_t largeur;
  size_t hauteur;
};

enum class TypeJeu { NORMAL, FOG_OF_WAR, FOR_OF_WAR_AMNESIQUE };

struct Parametres {
  TypeJeu typeJeu       = TypeJeu::NORMAL;
  std::string joueur    = "\u263A";
  uint8_t couleurJoueur = kRouge;
  size_t fogOfWar       = 5;
};

struct Monde {
  matrice_t labyrinthe;
  matrice_t murs;
  matrice_bool_t brouillard;
  Position2D posJoueur;
  Position2D posDrapeau;

  Parametres parametres;
};

#endif
