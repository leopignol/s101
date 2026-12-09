#include "affichage.h"
#include "jeu.h"
#include "types.h"

#include <sys/types.h>

#include <cstdlib>
#include <iostream>

using namespace std;

int main() {
  matrice_t labyrinthe;
  matrice_t murs;
  Position posJoueur;
  Position posDrapeau;
  ushort nbCoups = 0;

  initMatrice(labyrinthe, murs, posJoueur, posDrapeau);

  if (labyrinthe.size() == 0 || murs.size() == 0)
    exit(1);

  cout << "Création d'une matrice " << labyrinthe.size() << "x"
       << labyrinthe[0].size() << "." << endl;
  cout << "Appuyez sur n'importe quelle touche pour continuer." << endl;
  getch();

  afficherJeu(labyrinthe, murs);

  ppal(labyrinthe, murs, posJoueur, posDrapeau, nbCoups);

  return 0;
}
