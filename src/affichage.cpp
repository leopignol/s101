#include "constantes.h"
#include "jeu.h"
#include "types.h"

#include <sys/ioctl.h>

#include <cstdint>
#include <iostream>

using std::cout, std::endl, std::string;

void viderEcran() { cout << "\033[H\033[2J"; }
void couleurFg(uint8_t code) { cout << "\033[" << (unsigned)code << "m"; }
void couleurBg(uint8_t code) { cout << "\033[" << (unsigned)code + (code == kReset ? 0 : 10) << "m"; }

void afficherMatrice(const Monde &monde) {
  for (size_t i = 0; i < monde.labyrinthe.size(); ++i) {
    const ligne_t &ligne = monde.labyrinthe[i];
    for (size_t j = 0; j < ligne.size(); ++j) {
      const char &cellule = ligne[j];
      if (couleurs.contains(cellule))
        couleurFg(couleurs.at(cellule));

      switch (cellule) {
      case kMur: {
        string mur;
        char direction = monde.murs[i][j];
        if (direction < 0b0001 || direction > 0b1111)
          exit(1);

        if (monde.brouillard[i][j])
          cout << ' ';
        else
          cout << kDirections.at(direction);

        break;
      }
      case kJoueur:
        couleurFg(monde.parametres.couleurJoueur);
        cout << monde.parametres.joueur;
        break;
      default:
        cout << cellule;
      }

      couleurFg(kReset);
    }
    cout << endl;
  }
}

void afficherJeu(const Monde &monde) {
  viderEcran();

  cout << "Capture du drapeau" << endl;
  cout << "Pour se déplacer:" << endl;
  cout << "  Haut:   " << kHaut << endl;
  cout << "  Bas:    " << kBas << endl;
  cout << "  Gauche: " << kGauche << endl;
  cout << "  Droite: " << kDroite << endl;
  cout << "Abandonnez avec '!'" << endl;
  cout << endl;

  afficherMatrice(monde);
}
