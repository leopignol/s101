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
    initJeuFichier(argv[1], monde);
  else
    initMatrice(monde);

  if (monde.labyrinthe.size() == 0 || monde.murs.size() == 0) {
    cerr << "Labyrinthe invalide !" << endl;
    exit(1);
  }

  cout << "Création d'une matrice " << monde.labyrinthe.size() << "x" << monde.labyrinthe[0].size() << "." << endl;
  cout << "Mode: ";
  switch (monde.parametres.typeJeu) {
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
  if (monde.deuxJoueurs) {
    cout << "Deux joueurs." << endl;

    cout << "Joueur 1: ";
    couleurFg(monde.parametres.couleurJoueur1);
    cout << monde.parametres.joueur1;
    couleurFg(kReset);
    cout << endl;

    cout << "Joueur 2: ";
    couleurFg(monde.parametres.couleurJoueur2);
    cout << monde.parametres.joueur2;
    couleurFg(kReset);
    cout << endl;
  } else {
    cout << "1 joueur.";

    cout << "Joueur: ";
    couleurFg(monde.parametres.couleurJoueur1);
    cout << monde.parametres.joueur1;
    couleurFg(kReset);
    cout << endl;
  }

  cout << "Appuyez sur n'importe quelle touche pour continuer." << endl;
  getch();

  ppal(monde);

  return 0;
}
