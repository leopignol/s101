#ifndef TYPES_H
#define TYPES_H

#include "constantes.h"

#include <cstdint>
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

enum class TypeJeu { NORMAL, FOG_OF_WAR, AVEUGLE };

struct Parametres {
  TypeJeu typeJeu       = TypeJeu::FOG_OF_WAR;
  std::string joueur    = "\u263A";
  uint8_t couleurJoueur = kRouge;
  size_t rayon          = 5;
};

struct Joueur {
  uint8_t id;
  Position2D position;
  ushort nbCoups = 0;
};

struct Monde {
  matrice_t labyrinthe;
  matrice_t murs;
  matrice_bool_t brouillard;

  bool deuxJoueurs = true;

  Position2D posDrapeau;
  Joueur joueur1;
  Joueur joueur2;

  Parametres parametres;
};

#endif
