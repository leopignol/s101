#include "constantes.h"
#include "jeu.h"
#include "types.h"

#include <sys/types.h>

#include <cstdlib>
#include <iostream>

using namespace std;

int main(int argc, char *argv[]) {
  Monde monde;

  if (argc > 1)
    init_jeu_fichier(argv[1], monde);
  else
    init_matrice(monde);

  if (monde.labyrinthe.empty() || monde.murs.empty()) {
    cerr << "Labyrinthe invalide !" << endl;
    exit(1);
  }

  cout << "Création d'une matrice " << monde.labyrinthe.size() << "x" << monde.labyrinthe[0].size() << "." << endl;
  cout << "Mode: ";
  switch (monde.parametres.type_jeu) {
  case TypeJeu::NORMAL:
    cout << "Normal." << endl;
    break;
  case TypeJeu::FOG_OF_WAR:
    cout << "Fog of war (rayon: " << monde.parametres.rayon << ")." << endl;
    break;
  case TypeJeu::AVEUGLE:
    cout << "Aveugle (rayon: " << monde.parametres.rayon << ")." << endl;
    break;
  }
  if (monde.deux_joueurs) {
    cout << "Deux joueurs." << endl;

    cout << "Joueur 1: ";
    couleur_fg(monde.parametres.couleur_joueur_1);
    cout << monde.parametres.joueur_1;
    couleur_fg(kReset);
    cout << endl;

    cout << "Joueur 2: ";
    couleur_fg(monde.parametres.couleur_joueur_2);
    cout << monde.parametres.joueur_2;
    couleur_fg(kReset);
    cout << endl;
  } else {
    cout << "1 joueur." << endl;

    cout << "Joueur: ";
    couleur_fg(monde.parametres.couleur_joueur_1);
    cout << monde.parametres.joueur_1;
    couleur_fg(kReset);
    cout << endl;
  }
  if (monde.parametres.force_ASCII)
    cout << "ASCII uniquement." << endl;

  cout << "Appuyez sur n'importe quelle touche pour continuer." << endl;
  getch();

  ppal(monde);

  return 0;
}
