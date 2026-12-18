#include "ui.hpp"
#include "constantes.h"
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

void afficher_ligne_horizontal(size_t longueur, const std::string_view &remplissage, const std::string_view &debut = "",
                               const std::string_view &fin = "") {
  cout << debut;
  for (size_t idx = 0; idx < longueur; ++idx)
    cout << remplissage;
  cout << fin;
}

void afficher_ligne_horizontal(size_t longueur, const char &remplissage, const char &debut = ' ',
                               const char &fin = ' ') {
  cout << debut;
  for (size_t idx = 0; idx < longueur; ++idx)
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

void Bouton::afficher_ligne(size_t ligne, size_t largeur) const {
  if (ligne > HAUTEUR)
    throw invalid_argument("numero de ligne inconnu !");
  if (ligne == 0)
    afficher_haut(largeur);
  else if (ligne == 1)
    afficher_centre(largeur);
  else if (ligne == 2)
    afficher_bas(largeur);
}

void Bouton::afficher_haut(size_t largeur) const {
  if (selectionne) {
    cout << BoxChars::kCoinRondGaucheHaut << BoxChars::kCoinDroiteHaut << BoxChars::kCoinGaucheHaut;
    afficher_ligne_horizontal(largeur - 6, BoxChars::kLigneHorizontal);
    cout << BoxChars::kCoinRondDroiteHaut << BoxChars::kCoinGaucheHaut << BoxChars::kCoinDroiteHaut;

  } else {
    cout << kVide << BoxChars::kCoinGaucheHaut << BoxChars::kSeparateurHorizontalHaut;
    afficher_ligne_horizontal(largeur - 6, BoxChars::kLigneHorizontal);
    cout << BoxChars::kSeparateurHorizontalHaut << BoxChars::kCoinRondDroiteHaut << kVide;
  }
}

void Bouton::afficher_centre(size_t largeur) const {
  size_t remplissage        = largeur - text.size();
  size_t remplissage_gauche = remplissage / 2;
  if (selectionne) {
    cout << BoxChars::kLigneVertical << BoxChars::kSeparateurVerticalDoubleDroite
         << BoxChars::kSeparateurVerticalDoubleGauche;
    afficher_ligne_horizontal(remplissage_gauche, kVide);
    cout << text;
    afficher_ligne_horizontal(remplissage - remplissage_gauche, kVide);
    cout << BoxChars::kLigneVertical << BoxChars::kSeparateurVerticalDoubleGauche
         << BoxChars::kSeparateurVerticalDoubleDroite;
  } else {
    cout << kVide << BoxChars::kLigneVertical << BoxChars::kLigneVertical;
    afficher_ligne_horizontal(remplissage_gauche, kVide);
    cout << text;
    afficher_ligne_horizontal(remplissage - remplissage_gauche, kVide);
    cout << BoxChars::kLigneVertical << BoxChars::kLigneVertical << kVide;
  }
}

void Bouton::afficher_bas(size_t largeur) const {
  if (selectionne) {
    cout << BoxChars::kCoinRondGaucheBas << BoxChars::kCoinDroiteBas << BoxChars::kCoinGaucheBas;
    afficher_ligne_horizontal(largeur - 6, BoxChars::kLigneHorizontal);
    cout << BoxChars::kCoinRondDroiteBas << BoxChars::kCoinGaucheBas << BoxChars::kCoinDroiteBas;
  } else {
    cout << kVide << BoxChars::kCoinGaucheBas << BoxChars::kSeparateurHorizontalBas;
    afficher_ligne_horizontal(largeur - 6, BoxChars::kLigneHorizontal);
    cout << BoxChars::kSeparateurHorizontalBas << BoxChars::kCoinDroiteBas << kVide;
  }
}

void Menu::ajouter_bouton(Bouton &bouton) {
  boutons.push_back(bouton);
  selectionner(bouton);
}

Menu &Menu::operator<<(Bouton &bouton) {
  ajouter_bouton(bouton);
  return *this;
}

void Menu::afficher_boutons(Taille2D &taille) const {
  size_t largeur_bouton = taille.largeur / 3;
  for (size_t idx = 0; idx < boutons.size(); ++idx) {
    for (size_t ligne = 0; ligne < Bouton::HAUTEUR; ++ligne) {
      afficher_ligne_horizontal(largeur_bouton - 1, (string) " ", BoxChars::kLigneVertical);
      boutons[idx].afficher_ligne(ligne, largeur_bouton);
      afficher_ligne_horizontal(taille.largeur - (largeur_bouton * 2) - 1, (string) " ", BoxChars::kLigneVertical);
    }
  }
}

void Menu::selectionner(Bouton &bouton) {
  bouton.selectionne = true;
  if (bouton_actuel != NULL)
    bouton_actuel->selectionne = false;
  bouton_actuel = &bouton;
}

void Menu::afficher(Taille2D &taille) const {
  size_t rempissage_vertical = taille.hauteur - 3 - (boutons.size() * Bouton::HAUTEUR);
  size_t rempissage_haut     = rempissage_vertical / 2;
  afficher_titre(titre, taille.largeur - 2);
  afficher_ligne_horizontal(rempissage_haut, (string) " ", BoxChars::kLigneVertical);
  afficher_boutons(taille);
  afficher_ligne_horizontal(rempissage_vertical - rempissage_haut, (string) " ", BoxChars::kLigneVertical);
  afficher_ligne_horizontal(taille.largeur - 2, BoxChars::kLigneDoubleHorizontal, BoxChars::kCoinRondGaucheBas,
                            BoxChars::kCoinRondDroiteBas);
}

void Menu::suivant() {
  // TODO
}

void Menu::precedant() {
  // TODO
}

void Menu::tick(char action) {
  Taille2D taille = tailleTerminal();
  afficher(taille);
  if (action == k1Haut)
    suivant();
  if (action == k1Bas)
    precedant();
}
