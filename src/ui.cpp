#include "ui.h"
#include <iostream>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

using namespace std;

Taille2D tailleTerminal() {
  struct winsize terminal;
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal);

  return {(size_t)terminal.ws_col, (size_t)terminal.ws_row};
}

void afficher_ligne_horizontal(size_t longueur, const string &remplissage, const string &debut, const string &fin) {
  cout << debut;
  for (size_t i = 0; i < longueur; ++i)
    cout << remplissage;
  cout << fin;
}

void afficher_titre(const string &titre, size_t longueur) {
  if (titre.size() > longueur)
    throw invalid_argument("la longueur de 'titre' doit etre plus grande que 'longueur'");
  size_t a_remplire = longueur - titre.size();
  size_t avant_text = a_remplire / 2;
  size_t apres_text = a_remplire - avant_text;
  afficher_ligne_horizontal(avant_text, BoxChars::kLigneDoubleHorizontal, BoxChars::kCoinDoubleGaucheHaut,
                            BoxChars::kSeparateurVerticalDoubleGauche);
  cout << titre;
  afficher_ligne_horizontal(apres_text, BoxChars::kLigneDoubleHorizontal, BoxChars::kSeparateurVerticalDoubleGauche,
                            BoxChars::kCoinDoubleDroiteHaut);
}

const size_t Bouton::HAUTEUR = 3;

void Menu::ajouter_bouton(const Bouton &bouton) { boutons.push_back(bouton); }

Menu &Menu::operator<<(const Bouton &bouton) {
  ajouter_bouton(bouton);
  return *this;
}

void Menu::afficher(Taille2D taille) const {
  afficher_titre(titre, taille.largeur - 2);
  afficher_ligne_horizontal(taille.largeur - 2, BoxChars::kLigneDoubleHorizontal, BoxChars::kCoinRondGaucheBas, BoxChars::kCoinRondDroiteBas);
}