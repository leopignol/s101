#include "constantes.h"
#include "types.h"

#include <algorithm>
#include <cstdint>
#include <random>
#include <stack>
#include <vector>

bool est_valide(int ordonnee, int abscisse, size_t nbLignes, size_t nbColonnes) {
  return (ordonnee > 0 && ordonnee < static_cast<int>(nbLignes) - 1 && abscisse > 0 &&
          abscisse < static_cast<int>(nbColonnes) - 1);
}

void precalcul_murs(Monde &monde) {
  for (size_t i = 0; i < monde.labyrinthe.size(); ++i) {
    const ligne_t &ligne = monde.labyrinthe[i];
    for (size_t j = 0; j < ligne.size(); ++j) {
      const char &cellule = ligne[j];
      if (cellule != kMur)
        continue;

      bool haut   = (i > 0) && monde.labyrinthe[i - 1][j] == kMur;
      bool bas    = (i + 1 < monde.labyrinthe.size()) && monde.labyrinthe[i + 1][j] == kMur;
      bool gauche = (j > 0) && ligne[j - 1] == kMur;
      bool droite = (j + 1 < ligne.size()) && ligne[j + 1] == kMur;

      char direction = 0b0000;
      if (haut)
        direction |= (1U << 0);
      if (bas)
        direction |= (1U << 1);
      if (gauche)
        direction |= (1U << 2);
      if (droite)
        direction |= (1U << 3);

      monde.murs[i][j] = direction;
    }
  }
}

void generer_labyrinthe(Monde &monde, size_t nbLignes, size_t nbColonnes) {
  monde.labyrinthe.assign(nbLignes, ligne_t(nbColonnes, kMur));
  monde.murs.assign(nbLignes, ligne_t(nbColonnes, kMur));

  // Moteur aléatoire standard
  std::random_device generateurMateriel;
  std::mt19937 moteurAleatoire(generateurMateriel());

  // Déplacements cardinaux (haut, bas, gauche, droite) de 2 cases
  const int deltaOrdonnee[4] = {-2, 2, 0, 0};
  const int deltaAbscisse[4] = {0, 0, -2, 2};

  // 2. Point de départ pour creuser (abscisse = 1, ordonnee = 1)
  Position2D depart = {1, 1};

  monde.labyrinthe[depart.ordonnee][depart.abscisse] = kVide;

  std::stack<Position2D> pile;
  pile.push(depart);

  // 3. Boucle principale de retour sur trace (Backtracking)
  while (!pile.empty()) {
    Position2D actuelle = pile.top();

    std::vector<uint8_t> directions = {0, 1, 2, 3};
    std::shuffle(directions.begin(), directions.end(), moteurAleatoire);

    bool aAvance = false;
    for (int dir : directions) {
      size_t nouvelleOrdonnee = actuelle.ordonnee + deltaOrdonnee[dir];
      size_t nouvelleAbscisse = actuelle.abscisse + deltaAbscisse[dir];

      // Si la case à distance 2 est valide et n'a pas encore été visitée (est
      // un mur)
      if (est_valide(nouvelleOrdonnee, nouvelleAbscisse, nbLignes, nbColonnes) &&
          monde.labyrinthe[nouvelleOrdonnee][nouvelleAbscisse] == kMur) {

        size_t murOrdonnee = actuelle.ordonnee + deltaOrdonnee[dir] / 2;
        size_t murAbscisse = actuelle.abscisse + deltaAbscisse[dir] / 2;

        // Abattre le mur intermédiaire
        monde.labyrinthe[murOrdonnee][murAbscisse] = kVide;

        // Ouvrir la nouvelle case
        Position2D suivante = {nouvelleAbscisse, nouvelleOrdonnee};

        monde.labyrinthe[suivante.ordonnee][suivante.abscisse] = kVide;

        pile.push(suivante);
        aAvance = true;
        break;
      }
    }

    // Si aucune direction n'est possible, on dépile
    if (!aAvance)
      pile.pop();
  }

  // 4. Placer l'entrée (E) en haut et la sortie (S) en bas
  monde.labyrinthe[0][1] = kJoueur;
  monde.joueur_1         = {1, 0};

  if (monde.deux_joueurs) {
    monde.labyrinthe[1][1] = kJoueur;
    monde.joueur_2         = {1, 1};
  }

  // Cherche un passage ouvert sur l'avant-dernière ligne pour percer la sortie
  for (size_t col = nbColonnes - 2; col >= 1; --col) {
    if (monde.labyrinthe[nbLignes - 2][col] == kVide) {
      monde.labyrinthe[nbLignes - 1][col] = kDrapeau;

      monde.drapeau = {col, nbLignes - 1};
      break;
    }
  }

  precalcul_murs(monde);
}
