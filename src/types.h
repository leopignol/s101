#ifndef TYPES_H
#define TYPES_H

#include "constantes.h"

#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

typedef std::vector<char> ligne_t;
typedef std::vector<ligne_t> matrice_t;
typedef std::vector<std::vector<bool>> matrice_bool_t;

struct Position2D {
  size_t abscisse;
  size_t ordonnee;

  bool operator==(const Position2D &) const = default;
};

struct Taille2D {
  size_t largeur;
  size_t hauteur;
};

enum class TypeJeu { NORMAL, FOG_OF_WAR, AVEUGLE };

enum class Cycle { JOUR, NUIT };

struct Parametres {
  TypeJeu typeJeu        = TypeJeu::NORMAL;
  std::string joueur1    = "\u263A";
  std::string joueur2    = "\u263A";
  uint8_t couleurJoueur1 = kRouge;
  uint8_t couleurJoueur2 = kBleu;
  size_t rayon           = 5;
  uint8_t dureeCycle     = 25;
};

struct Monde {
  matrice_t labyrinthe;
  matrice_t murs;
  matrice_bool_t brouillard;

  bool deuxJoueurs = true;

  Position2D drapeau;
  Position2D joueur1;
  Position2D joueur2;
  Cycle cycle    = Cycle::JOUR;
  ushort nbCoups = 0;

  Parametres parametres;
};

#endif
