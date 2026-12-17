#include "affichage.h"
#include "constantes.h"
#include "labyrinthe.h"
#include "types.h"
#include "ui.hpp"

#include <cmath>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

#include <algorithm>
#include <cctype>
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
    cerr << "Le fichier \"" << fichier << "\" n'existe pas\u0020!" << endl;
    exit(1);
  }

  bool checkJoueur  = false;
  bool checkDrapeau = false;
  bool checkGrille  = false;

  string ligne;
  while (getline(entree, ligne))
    parseLigneFichier(ligne, nbLignes, nbColonnes, monde.posJoueur, monde.posDrapeau, matriceStr, checkJoueur,
                      checkDrapeau, checkGrille);

  if (matriceStr.size() == 0 || matriceStr.size() != nbLignes || matriceStr[0].size() != nbColonnes) {
    cerr << "Matrice invalide\u0020!" << endl;
    exit(1);
  }

  monde.labyrinthe.assign(matriceStr.size(), ligne_t(nbColonnes, kVide));
  monde.murs.assign(matriceStr.size(), ligne_t(nbColonnes, kVide));
  for (size_t i = 0; i < matriceStr.size(); ++i) {
    string ligne = matriceStr[i];
    for (size_t j = 0; j < ligne.size(); ++j)
      monde.labyrinthe[i][j] = ligne[j];
  }

  monde.labyrinthe[monde.posJoueur.ordonnee][monde.posJoueur.abscisse]   = kJoueur;
  monde.labyrinthe[monde.posDrapeau.ordonnee][monde.posDrapeau.abscisse] = kDrapeau;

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

void coupJeton(matrice_t &matrice, char direction, Position2D &position, ushort &nbCoups) {
  char jeton;

  switch (tolower(direction)) {
  case kHaut:
    if (position.ordonnee == 0) {
      cout << '\a';
      return;
    }
    if (matrice[position.ordonnee - 1][position.abscisse] == kMur) {
      cout << '\a';
      return;
    }

    jeton                                             = matrice[position.ordonnee][position.abscisse];
    matrice[position.ordonnee][position.abscisse]     = kVide;
    matrice[position.ordonnee - 1][position.abscisse] = jeton;
    --position.ordonnee;

    break;

  case kBas:
    if (position.ordonnee == matrice.size() - 1) {
      cout << '\a';
      return;
    }
    if (matrice[position.ordonnee + 1][position.abscisse] == kMur) {
      cout << '\a';
      return;
    }

    jeton                                             = matrice[position.ordonnee][position.abscisse];
    matrice[position.ordonnee][position.abscisse]     = kVide;
    matrice[position.ordonnee + 1][position.abscisse] = jeton;
    ++position.ordonnee;

    break;

  case kGauche:
    if (position.abscisse == 0) {
      cout << '\a';
      return;
    }
    if (matrice[position.ordonnee][position.abscisse - 1] == kMur) {
      cout << '\a';
      return;
    }

    jeton                                             = matrice[position.ordonnee][position.abscisse];
    matrice[position.ordonnee][position.abscisse]     = kVide;
    matrice[position.ordonnee][position.abscisse - 1] = jeton;
    --position.abscisse;

    break;

  case kDroite:
    if (position.abscisse == matrice[0].size() - 1) {
      cout << '\a';
      return;
    }
    if (matrice[position.ordonnee][position.abscisse + 1] == kMur) {
      cout << '\a';
      return;
    }

    jeton                                             = matrice[position.ordonnee][position.abscisse];
    matrice[position.ordonnee][position.abscisse]     = kVide;
    matrice[position.ordonnee][position.abscisse + 1] = jeton;
    ++position.abscisse;

    break;

  default:
    return;
  }

  ++nbCoups;
}

void avancerBrouillard(Monde &monde) {
  for (size_t i = 0; i < monde.brouillard.size(); ++i) {
    for (size_t j = 0; j < monde.brouillard[i].size(); ++j) {
      size_t abscisseJoueur =
          (monde.posJoueur.abscisse > j) ? (monde.posJoueur.abscisse - j) : (j - monde.posJoueur.abscisse);
      size_t ordonneeJoueur =
          (monde.posJoueur.ordonnee > i) ? (monde.posJoueur.ordonnee - i) : (i - monde.posJoueur.ordonnee);
      double distanceJoueur = sqrt(pow((double)abscisseJoueur, 2) + pow((double)ordonneeJoueur, 2));

      size_t abscisseDrapeau =
          (monde.posDrapeau.abscisse > j) ? (monde.posDrapeau.abscisse - j) : (j - monde.posDrapeau.abscisse);
      size_t ordonneeDrapeau =
          (monde.posDrapeau.ordonnee > i) ? (monde.posDrapeau.ordonnee - i) : (i - monde.posDrapeau.ordonnee);
      double distanceDrapeau = sqrt(pow((double)abscisseDrapeau, 2) + pow((double)ordonneeDrapeau, 2));

      if (distanceJoueur <= monde.parametres.fogOfWar || distanceDrapeau <= monde.parametres.fogOfWar)
        monde.brouillard[i][j] = false;
    }
  }
}

void ppal(Monde &monde) {
  monde.brouillard.assign(monde.labyrinthe.size(), vector<bool>(monde.labyrinthe[0].size(), true));
  ushort nbCoups;
  getch();
  avancerBrouillard(monde);
  afficherJeu(monde);

  char action;
  while (true) {
    action = getch();

    if (action == '!') {
      cout << "Dommage\u0020! Vous avez abandonné après " << nbCoups << " coups." << endl;
      break;
    }

    coupJeton(monde.labyrinthe, action, monde.posJoueur, nbCoups);
    avancerBrouillard(monde);
    afficherJeu(monde);

    if (monde.posJoueur.abscisse == monde.posDrapeau.abscisse &&
        monde.posJoueur.ordonnee == monde.posDrapeau.ordonnee) {
      cout << "Bravo\u0020! Vous avez gagné après " << nbCoups << " coups." << endl;
      break;
    }
  }
}
