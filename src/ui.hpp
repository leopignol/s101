#ifndef UI_H
#define UI_H
#include "types.h"
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace BoxChars {

  const std::string kCoinDoubleDroiteHaut = "\u2552";
  const std::string kCoinDoubleGaucheHaut = "\u2555";

  const std::string kCoinDroiteHaut = "\u2510";
  const std::string kCoinGaucheHaut = "\u250C";
  const std::string kCoinDroiteBas  = "\u2518";
  const std::string kCoinGaucheBas  = "\u2514";

  const std::string kCoinRondDroiteHaut = "\u256D";
  const std::string kCoinRondGaucheHaut = "\u256E";
  const std::string kCoinRondDroiteBas  = "\u256F";
  const std::string kCoinRondGaucheBas  = "\u2570";

  const std::string kLigneDoubleHorizontal = "\u2550";

  const std::string kSeparateurVerticalDoubleDroite = "\u255E";
  const std::string kSeparateurVerticalDoubleGauche = "\u2561";

  const std::string kSeparateurHorizontalHaut = "\u252C";
  const std::string kSeparateurHorizontalBas  = "\u2534";

  const std::string kLigneVertical   = "\u2500";
  const std::string kLigneHorizontal = "\u2502";

} // namespace BoxChars

void afficher_ligne_horizontal(size_t longueur, const std::string_view &remplissage, const std::string_view &debut,
                               const std::string_view &fin);

void afficher_titre(const std::string &titre, size_t longueur);

class Bouton {
public:
  static const size_t HAUTEUR;
  bool selectionne = false;

private:
  std::string text;
  std::function<void()> action;

public:
  Bouton(std::string text, std::function<void()> action) : text(text), action(action) {}

  void afficher_ligne(size_t ligne, size_t largeur) const;

private:
  void afficher_haut(size_t largeur) const;
  void afficher_centre(size_t largeur) const;
  void afficher_bas(size_t largeur) const;
};

class Menu {
private:
  std::string titre;
  std::vector<Bouton> boutons;
  Bouton *bouton_actuel = NULL;

public:
  Menu(std::string titre) : titre(titre) {}

  void ajouter_bouton(Bouton &boutton);

  Menu &operator<<(Bouton &bouton);

  void tick(char action);

  void boucle();

private:
  void suivant();

  void precedant();

  void selectionner(Bouton &bouton);

  void afficher(Taille2D &taille) const;

  void afficher_boutons(Taille2D &taille) const;
};

Taille2D tailleTerminal();

#endif
