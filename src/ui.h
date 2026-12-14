#ifndef UI_H
#define UI_H
#include <functional>
#include <string>
#include "types.h"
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

void afficher_ligne_horizontal(size_t longueur, const std::string &remplissage,
                               const std::string &debut = "", const std::string &fin = "");

void afficher_titre(size_t longueur, const std::string &remplissage, const std::string &debut = "",
                    const std::string &fin = "");

class Bouton {
public:
  static size_t HAUTEUR;
private:
  std::string text;
  std::function<void()> action;

public:
  Bouton(std::string text, std::function<void()> action) : text(text), action(action) {}

  void afficher_ligne(size_t ligne) const;
};

class Menu {
private:
  std::string titre;
  std::vector<Bouton> boutons;

public:
  Menu(std::string titre) : titre(titre) {}

  void ajouter_bouton(const Bouton &boutton);

  Menu &operator<<(const Bouton &bouton);

  void afficher(Taille2D taille) const;
};

Taille2D tailleTerminal();

#endif