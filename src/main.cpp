#include "jeu.h"
#include "types.h"

#include <sys/types.h>

#include <cstdlib>
#include <iostream>

using namespace std;

int main(int argc, char *argv[]) {
  Monde monde;

  string joueur = "";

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
  if (monde.deuxJoueurs)
    cout << "Deux joueurs." << endl;
  else
    cout << "Un joueur." << endl;

  cout << "Appuyez sur n'importe quelle touche pour continuer." << endl;
  getch();

  ppal(monde);

  return 0;
}
