#include "constantes.h"
#include "jeu.h"
#include "types.h"
#include "util.h"

#include <sys/ioctl.h>

#include <cstdint>
#include <iostream>

using std::cout, std::endl, std::string;

void vider_ecran() { cout << "\033[H\033[2J"; }
void couleur_fg(uint8_t code) { cout << "\033[" << (unsigned)code << "m"; }
void couleur_bg(uint8_t code) { cout << "\033[" << (unsigned)code + (code == kReset ? 0 : 10) << "m"; }

void afficher_matrice(const Monde &monde) {
  switch (monde.cycle) {
  case Cycle::JOUR:
    couleur_bg(kBlanc);
    break;
  case Cycle::NUIT:
    couleur_bg(kNoir);
    break;
  }
  for (size_t i = 0; i < monde.labyrinthe.size(); ++i) {
    const ligne_t &ligne = monde.labyrinthe[i];
    for (size_t j = 0; j < ligne.size(); ++j) {
      const char &cellule = ligne[j];
      if (couleurs.contains(cellule))
        couleur_fg(couleurs.at(cellule));

      if (monde.parametres.force_ASCII) {
        if (cellule == kJoueur) {
          if (Position2D{j, i} == monde.joueur_1)
            couleur_fg(monde.parametres.couleur_joueur_1);
          else if (Position2D{j, i} == monde.joueur_2)
            couleur_fg(monde.parametres.couleur_joueur_2);
        }
        cout << cellule;
      } else {
        switch (cellule) {
        case kMur: {
          string mur;
          char direction = monde.murs[i][j];
          if (direction < 0b0001 || direction > 0b1111)
            quitter("Matrice de direction invalide !");

          switch (monde.parametres.type_jeu) {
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
            if (dans_cercle(monde.joueur_1, {j, i}, monde.parametres.rayon) ||
                (monde.deux_joueurs && dans_cercle(monde.joueur_2, {j, i}, monde.parametres.rayon)))
              cout << kDirections.at(direction);
            else
              cout << ' ';
            break;
          }

          break;
        }
        case kJoueur:
          if (Position2D{j, i} == monde.joueur_1) {
            couleur_fg(monde.parametres.couleur_joueur_1);
            cout << monde.parametres.joueur_1;
          } else if (Position2D{j, i} == monde.joueur_2) {
            couleur_fg(monde.parametres.couleur_joueur_2);
            cout << monde.parametres.joueur_2;
          }
          break;
        default:
          cout << cellule;
        }
      }

      switch (monde.cycle) {
      case Cycle::JOUR:
        couleur_bg(kBlanc);
        break;
      case Cycle::NUIT:
        couleur_bg(kNoir);
        break;
      }
    }
    cout << endl;
  }
  couleur_bg(kReset);
}

void afficher_jeu(const Monde &monde) {
  vider_ecran();

  cout << "Capture du drapeau" << endl;
  cout << "Pour se déplacer:" << endl;
  cout << "  Haut:   " << k1Haut << (monde.deux_joueurs ? " | " + std::string(1, k2Haut) : "") << endl;
  cout << "  Bas:    " << k1Bas << (monde.deux_joueurs ? " | " + std::string(1, k2Bas) : "") << endl;
  cout << "  Gauche: " << k1Gauche << (monde.deux_joueurs ? " | " + std::string(1, k2Gauche) : "") << endl;
  cout << "  Droite: " << k1Droite << (monde.deux_joueurs ? " | " + std::string(1, k2Droite) : "") << endl;
  cout << "Abandonnez avec '!'" << endl;
  cout << endl;

  afficher_matrice(monde);
}
