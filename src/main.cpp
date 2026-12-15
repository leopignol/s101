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
    cerr << "Labyrinthe invalide\u0020!" << endl;
    exit(1);
  }

  cout << "Création d'une matrice " << monde.labyrinthe.size() << "x" << monde.labyrinthe[0].size() << "." << endl;
  cout << "Appuyez sur n'importe quelle touche pour continuer." << endl;

  ppal(monde);

  return 0;
}
