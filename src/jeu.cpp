#include "affichage.h"
#include "constantes.h"
#include "labyrinthe.h"
#include "types.h"

#include <sys/ioctl.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

#include <cctype>
#include <cstdlib>
#include <iostream>

using std::cin, std::cout, std::endl;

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

void initMatrice(matrice_t &matrice, matrice_t &matriceDirection,
                 Position &posJoueur, Position &posDrapeau) {
  size_t nbLignes   = 0;
  size_t nbColonnes = 0;

  cout << "Entrez le nombre de lignes (>= 5, 0 pour auto) : ";
  cin >> nbLignes;
  if (nbLignes == 0) {
    struct winsize terminal;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal);

    nbLignes   = (size_t)terminal.ws_row - 7 - 1;
    nbColonnes = (size_t)terminal.ws_col - 1;

    if (nbLignes % 2 == 0)
      --nbLignes;
    if (nbColonnes % 2 == 0)
      --nbColonnes;
  } else {
    if (nbLignes < 5)
      nbLignes = 5;
    if (nbLignes % 2 == 0)
      cout << "(Ajustement a " << ++nbLignes
           << " lignes pour un cadre regulier)" << endl;

    cout << "Entrez le nombre de colonnes (>= 5) : ";
    cin >> nbColonnes;
    if (nbColonnes < 5)
      nbColonnes = 5;
    if (nbColonnes % 2 == 0)
      cout << "(Ajustement a " << ++nbColonnes
           << " colonnes pour un cadre regulier)" << endl;
  }

  genererLabyrinthe(matrice, matriceDirection, nbLignes, nbColonnes, posJoueur,
                    posDrapeau);
}

void coupJeton(matrice_t &matrice, char direction, Position &position,
               ushort &nbCoups) {
  char jeton;

  switch (tolower(direction)) {
  case kHaut:
    if (position.ordonnee == 0)
      return;
    if (matrice[position.ordonnee - 1][position.abscisse] == kMur)
      return;

    jeton = matrice[position.ordonnee][position.abscisse];
    matrice[position.ordonnee][position.abscisse]     = kVide;
    matrice[position.ordonnee - 1][position.abscisse] = jeton;
    --position.ordonnee;

    break;

  case kBas:
    if (position.ordonnee == matrice.size() - 1)
      return;
    if (matrice[position.ordonnee + 1][position.abscisse] == kMur)
      return;

    jeton = matrice[position.ordonnee][position.abscisse];
    matrice[position.ordonnee][position.abscisse]     = kVide;
    matrice[position.ordonnee + 1][position.abscisse] = jeton;
    ++position.ordonnee;

    break;

  case kGauche:
    if (position.abscisse == 0)
      return;
    if (matrice[position.ordonnee][position.abscisse - 1] == kMur)
      return;

    jeton = matrice[position.ordonnee][position.abscisse];
    matrice[position.ordonnee][position.abscisse]     = kVide;
    matrice[position.ordonnee][position.abscisse - 1] = jeton;
    --position.abscisse;

    break;

  case kDroite:
    if (position.abscisse == matrice[0].size() - 1)
      return;
    if (matrice[position.ordonnee][position.abscisse + 1] == kMur)
      return;

    jeton = matrice[position.ordonnee][position.abscisse];
    matrice[position.ordonnee][position.abscisse]     = kVide;
    matrice[position.ordonnee][position.abscisse + 1] = jeton;
    ++position.abscisse;

    break;

  default:
    return;
  }

  ++nbCoups;
}

void ppal(matrice_t &matrice, matrice_t &matriceDirection, Position &posJoueur,
          Position &posDrapeau, ushort nbCoups) {
  char action;
  while (true) {
    action = getch();

    if (action == '!') {
      cout << "Dommage! Vous avez abandonné après " << nbCoups << " coups."
           << endl;
      break;
    }

    coupJeton(matrice, action, posJoueur, nbCoups);
    afficherJeu(matrice, matriceDirection);

    if (posJoueur.abscisse == posDrapeau.abscisse &&
        posJoueur.ordonnee == posDrapeau.ordonnee) {
      cout << "Bravo! Vous avez gagné après " << nbCoups << " coups." << endl;
      break;
    }
  }
}
