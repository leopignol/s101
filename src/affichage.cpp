#include "constantes.h"
#include "jeu.h"
#include "types.h"

#include <sys/ioctl.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

#include <cstdint>
#include <iostream>

using std::cout, std::endl, std::string;

void viderEcran() { cout << "\033[H\033[2J"; }
void couleurFg(uint8_t code) { cout << "\033[" << (unsigned)code << "m"; }
void couleurBg(uint8_t code) { cout << "\033[" << (unsigned)code + (code == kReset ? 0 : 10) << "m"; }

void afficherMatrice(const matrice_t &matrice, const matrice_t &matriceDirection) {
  for (size_t i = 0; i < matrice.size(); ++i) {
    const ligne_t &ligne = matrice[i];
    for (size_t j = 0; j < ligne.size(); ++j) {
      const char &cellule = ligne[j];
      switch (cellule) {
      case kMur: {
        couleurFg(kMagenta);

        string mur;
        char direction = matriceDirection[i][j];
        if (direction < 0b0001 || direction > 0b1111)
          exit(48);

        cout << kDirections.at(direction);

        couleurFg(kReset);
        break;
      }
      case kJoueur:
        cout << "\u263A";
        break;
      default:
        cout << cellule;
      }
    }
    cout << endl;
  }
}

void afficherJeu(const matrice_t &matrice, const matrice_t &matriceDirection) {
  viderEcran();

  cout << "Capture du drapeau" << endl;
  cout << "Pour se déplacer:" << endl;
  cout << "  Haut:   " << kHaut << endl;
  cout << "  Bas:    " << kBas << endl;
  cout << "  Gauche: " << kGauche << endl;
  cout << "  Droite: " << kDroite << endl;
  cout << "Abandonnez avec '!'" << endl;
  cout << endl;

  afficherMatrice(matrice, matriceDirection);
}

Taille2D tailleTerminal() {
  struct winsize terminal;
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal);

  return {(size_t)terminal.ws_col, (size_t)terminal.ws_row};
}
