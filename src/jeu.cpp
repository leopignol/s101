#include "affichage.h"
#include "constantes.h"
#include "labyrinthe.h"
#include "types.h"
#include "ui.hpp"

#include <sys/ioctl.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using std::cin, std::cout, std::cerr, std::endl, std::string, std::vector;

char getch() {
  char buf = 0;
  struct termios old_tio, new_tio;

  tcgetattr(STDIN_FILENO, &old_tio);
  new_tio = old_tio;
  new_tio.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);

  read(STDIN_FILENO, &buf, 1);

  tcsetattr(STDIN_FILENO, TCSANOW, &old_tio);

  return buf;
}

void trim(string &s) {
  s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) { return !std::isspace(ch); }));
  s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !std::isspace(ch); }).base(), s.end());
}

void parseLigneFichier(string &ligne, size_t &nbLignes, size_t &nbColonnes, Position2D &posJoueur,
                       Position2D &posDrapeau, vector<string> &matriceStr, bool &checkJoueur, bool &checkDrapeau,
                       bool &checkGrille) {
  trim(ligne);

  if (ligne.starts_with("joueur:")) {
    checkJoueur  = true;
    checkDrapeau = false;
    checkGrille  = false;
  }

  else if (ligne.starts_with("drapeau:")) {
    checkJoueur  = false;
    checkDrapeau = true;
    checkGrille  = false;
  }

  else if (ligne.starts_with("grille:")) {
    checkJoueur  = false;
    checkDrapeau = false;
    checkGrille  = true;
  }

  else if (ligne.starts_with("nbLignes:")) {
    string value = ligne.substr(9);
    trim(value);
    nbLignes = std::stoul(value);
  }

  else if (ligne.starts_with("nbColonnes:")) {
    string value = ligne.substr(11);
    trim(value);
    nbColonnes = std::stoul(value);
  }

  else if (ligne.starts_with("abscisse:")) {
    string value = ligne.substr(9);
    trim(value);
    if (checkJoueur)
      posJoueur.abscisse = std::stoul(value);
    if (checkDrapeau)
      posDrapeau.abscisse = std::stoul(value);
  }

  else if (ligne.starts_with("ordonnee:")) {
    string value = ligne.substr(9);
    trim(value);
    if (checkJoueur)
      posJoueur.ordonnee = std::stoul(value);
    if (checkDrapeau)
      posDrapeau.ordonnee = std::stoul(value);
  }

  else if (checkGrille)
    matriceStr.push_back(ligne);
}

void initJeuFichier(char *fichier, Monde &monde) {
  vector<string> matriceStr;
  size_t nbLignes   = 0;
  size_t nbColonnes = 0;

  std::ifstream entree(fichier);
  if (!entree.is_open()) {
    cerr << "Le fichier \"" << fichier << "\" n'existe pas !" << endl;
    exit(1);
  }

  bool checkJoueur  = false;
  bool checkDrapeau = false;
  bool checkGrille  = false;

  string ligne;
  while (getline(entree, ligne))
    parseLigneFichier(ligne, nbLignes, nbColonnes, monde.joueur1.position, monde.posDrapeau, matriceStr, checkJoueur,
                      checkDrapeau, checkGrille);

  if (matriceStr.size() == 0 || matriceStr.size() != nbLignes || matriceStr[0].size() != nbColonnes) {
    cerr << "Matrice invalide !" << endl;
    exit(1);
  }

  monde.labyrinthe.assign(matriceStr.size(), ligne_t(nbColonnes, kVide));
  monde.murs.assign(matriceStr.size(), ligne_t(nbColonnes, kVide));
  for (size_t i = 0; i < matriceStr.size(); ++i) {
    string ligne = matriceStr[i];
    for (size_t j = 0; j < ligne.size(); ++j)
      monde.labyrinthe[i][j] = ligne[j];
  }

  monde.labyrinthe[monde.joueur1.position.ordonnee][monde.joueur1.position.abscisse] = kJoueur;
  monde.labyrinthe[monde.posDrapeau.ordonnee][monde.posDrapeau.abscisse]             = kDrapeau;

  // precalculMurs(labyrinthe, murs);

  entree.close();
}

void initMatrice(Monde &monde) {
  size_t nbLignes   = 0;
  size_t nbColonnes = 0;

  cout << "Entrez le nombre de lignes (>= 5, 0 pour auto) : ";
  cin >> nbLignes;
  if (nbLignes == 0) {
    Taille2D terminal = tailleTerminal();

    nbLignes   = terminal.hauteur - 7 - 1;
    nbColonnes = terminal.largeur - 1;

    if (nbLignes % 2 == 0)
      --nbLignes;
    if (nbColonnes % 2 == 0)
      --nbColonnes;
  } else {
    if (nbLignes < 5)
      nbLignes = 5;
    if (nbLignes % 2 == 0)
      cout << "(Ajustement a " << ++nbLignes << " lignes pour un cadre regulier)" << endl;

    cout << "Entrez le nombre de colonnes (>= 5) : ";
    cin >> nbColonnes;
    if (nbColonnes < 5)
      nbColonnes = 5;
    if (nbColonnes % 2 == 0)
      cout << "(Ajustement a " << ++nbColonnes << " colonnes pour un cadre regulier)" << endl;
  }

  genererLabyrinthe(monde, nbLignes, nbColonnes);
}

void mouvement(Monde &monde, const char &direction) {
  char jeton;

  Position2D &position = monde.joueur1.position;
  if (tolower(direction) == k1Haut || tolower(direction) == k1Bas || tolower(direction) == k1Gauche ||
      tolower(direction) == k1Droite)
    position = monde.joueur1.position;
  else if (tolower(direction) == k2Haut || tolower(direction) == k2Bas || tolower(direction) == k2Gauche ||
           tolower(direction) == k2Droite)
    position = monde.joueur2.position;
  else
    return;

  switch (tolower(direction)) {
  case k1Haut:
  case k2Haut:
    if (position.ordonnee == 0) {
      cout << '\a';
      return;
    }
    if (monde.labyrinthe[position.ordonnee - 1][position.abscisse] == kMur) {
      cout << '\a';
      return;
    }

    jeton = monde.labyrinthe[position.ordonnee][position.abscisse];

    monde.labyrinthe[position.ordonnee][position.abscisse]     = kVide;
    monde.labyrinthe[position.ordonnee - 1][position.abscisse] = jeton;
    --position.ordonnee;

    break;

  case k1Bas:
  case k2Bas:
    if (position.ordonnee == monde.labyrinthe.size() - 1) {
      cout << '\a';
      return;
    }
    if (monde.labyrinthe[position.ordonnee + 1][position.abscisse] == kMur) {
      cout << '\a';
      return;
    }

    jeton = monde.labyrinthe[position.ordonnee][position.abscisse];

    monde.labyrinthe[position.ordonnee][position.abscisse]     = kVide;
    monde.labyrinthe[position.ordonnee + 1][position.abscisse] = jeton;
    ++position.ordonnee;

    break;

  case k1Gauche:
  case k2Gauche:
    if (position.abscisse == 0) {
      cout << '\a';
      return;
    }
    if (monde.labyrinthe[position.ordonnee][position.abscisse - 1] == kMur) {
      cout << '\a';
      return;
    }

    jeton = monde.labyrinthe[position.ordonnee][position.abscisse];

    monde.labyrinthe[position.ordonnee][position.abscisse]     = kVide;
    monde.labyrinthe[position.ordonnee][position.abscisse - 1] = jeton;
    --position.abscisse;

    break;

  case k1Droite:
  case k2Droite:
    if (position.abscisse == monde.labyrinthe[0].size() - 1) {
      cout << '\a';
      return;
    }
    if (monde.labyrinthe[position.ordonnee][position.abscisse + 1] == kMur) {
      cout << '\a';
      return;
    }

    jeton = monde.labyrinthe[position.ordonnee][position.abscisse];

    monde.labyrinthe[position.ordonnee][position.abscisse]     = kVide;
    monde.labyrinthe[position.ordonnee][position.abscisse + 1] = jeton;
    ++position.abscisse;

    break;
  }
}

bool dansCercle(Position2D a, Position2D b, size_t max) {
  size_t abscisse = (a.abscisse > b.abscisse) ? (a.abscisse - b.abscisse) : (b.abscisse - a.abscisse);
  size_t ordonnee = (a.ordonnee > b.ordonnee) ? (a.ordonnee - b.ordonnee) : (b.ordonnee - a.ordonnee);
  double distance = sqrt(pow((double)abscisse, 2) + pow((double)ordonnee, 2));

  return distance <= max;
}

void avancerBrouillard(Monde &monde) {
  for (size_t i = 0; i < monde.brouillard.size(); ++i) {
    for (size_t j = 0; j < monde.brouillard[i].size(); ++j) {
      if (dansCercle(monde.joueur1.position, {j, i}, monde.parametres.rayon) ||
          (monde.deuxJoueurs && dansCercle(monde.joueur2.position, {j, i}, monde.parametres.rayon)) ||
          dansCercle(monde.posDrapeau, {j, i}, monde.parametres.rayon))
        monde.brouillard[i][j] = false;
    }
  }
}

void ppal(Monde &monde) {
  monde.brouillard.assign(monde.labyrinthe.size(), vector<bool>(monde.labyrinthe[0].size(), true));
  avancerBrouillard(monde);
  afficherJeu(monde);

  char action;
  while (true) {
    action = getch();

    if (action == '!') {
      if (monde.deuxJoueurs)
        cout << "Dommage ! Vous avez abandonné après " << monde.joueur1.nbCoups << " coups du joueur 1 et "
             << monde.joueur2.nbCoups << " du joueur 2." << endl;
      else
        cout << "Dommage ! Vous avez abandonné après " << monde.joueur1.nbCoups << " coups." << endl;
      break;
    }

    mouvement(monde, action);
    avancerBrouillard(monde);
    afficherJeu(monde);

    if (monde.joueur1.position.abscisse == monde.posDrapeau.abscisse &&
        monde.joueur1.position.ordonnee == monde.posDrapeau.ordonnee) {
      if (monde.deuxJoueurs)
        cout << "Bravo ! Le joueur 1 a gagné après " << monde.joueur1.nbCoups << " coups." << endl;
      else
        cout << "Bravo ! Vous avez gagné après " << monde.joueur1.nbCoups << " coups." << endl;
      break;
    }
    if (monde.joueur2.position.abscisse == monde.posDrapeau.abscisse &&
        monde.joueur2.position.ordonnee == monde.posDrapeau.ordonnee) {
      cout << "Bravo ! Le joueur 2 a gagné après " << monde.joueur2.nbCoups << " coups." << endl;
      break;
    }
  }
}
