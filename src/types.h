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
  TypeJeu type_jeu         = TypeJeu::NORMAL;
  std::string joueur_1     = "\u263A";
  std::string joueur_2     = "\u263B";
  uint8_t couleur_joueur_1 = kRouge;
  uint8_t couleur_joueur_2 = kBleu;
  uint8_t couleur_drapeau  = kVert;
  size_t rayon             = 5;
  uint8_t duree_cycle      = 25;
  bool force_ASCII         = false;
};

struct Monde {
  matrice_t labyrinthe;
  matrice_t murs;
  matrice_bool_t brouillard;

  bool deux_joueurs = false;

  ushort nb_coups = 0;
  Position2D drapeau;
  Position2D joueur_1;
  Position2D joueur_2;
  Cycle cycle = Cycle::JOUR;

  Parametres parametres;
};

#endif
