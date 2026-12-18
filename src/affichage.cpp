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
  switch (monde.cycle) {
  case Cycle::JOUR:
    couleurBg(kWhite);
    break;
  case Cycle::NUIT:
    couleurBg(kNoir);
    break;
  }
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

        switch (monde.parametres.typeJeu) {
        case TypeJeu::NORMAL:
          cout << kDirections.at(direction);
          break;
        case TypeJeu::FOG_OF_WAR:
          if (monde.brouillard[i][j])
            cout << ' ';
          else
            cout << kDirections.at(direction);
          break;
        case TypeJeu::AVEUGLE:
          if (dansCercle(monde.joueur1, {j, i}, monde.parametres.rayon) ||
              (monde.deuxJoueurs && dansCercle(monde.joueur2, {j, i}, monde.parametres.rayon)))
            cout << kDirections.at(direction);
          else
            cout << ' ';
          break;
        }

        break;
      }
      case kJoueur:
        if (Position2D{j, i} == monde.joueur1) {
          couleurFg(monde.parametres.couleurJoueur1);
          cout << monde.parametres.joueur1;
        } else if (Position2D{j, i} == monde.joueur2) {
          couleurFg(monde.parametres.couleurJoueur2);
          cout << monde.parametres.joueur2;
        }
        break;
      default:
        cout << cellule;
      }

      switch (monde.cycle) {
      case Cycle::JOUR:
        couleurBg(kWhite);
        break;
      case Cycle::NUIT:
        couleurBg(kNoir);
        break;
      }
    }
    cout << endl;
  }
  couleurBg(kReset);
}

void afficherJeu(const Monde &monde) {
  viderEcran();

  cout << "Capture du drapeau" << endl;
  cout << "Pour se déplacer:" << endl;
  cout << "  Haut:   " << k1Haut << (monde.deuxJoueurs ? " | " + std::string(1, k2Haut) : "") << endl;
  cout << "  Bas:    " << k1Bas << (monde.deuxJoueurs ? " | " + std::string(1, k2Bas) : "") << endl;
  cout << "  Gauche: " << k1Gauche << (monde.deuxJoueurs ? " | " + std::string(1, k2Gauche) : "") << endl;
  cout << "  Droite: " << k1Droite << (monde.deuxJoueurs ? " | " + std::string(1, k2Droite) : "") << endl;
  cout << "Abandonnez avec '!'" << endl;
  cout << endl;

  afficherMatrice(monde);
}
