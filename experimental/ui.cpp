#include <iostream>
#include <ui.h>

using namespace std;

void afficher_ligne_vertical(size_t longueur, const string &remplissage, const string &debut = "",
                             const string &fin = "") {
  cout << debut;
  for (size_t i = 0; i < longueur; ++i)
    cout << remplissage;
  cout << fin;
}

void afficher_titre(const string &titre, size_t longueur, const string &remplissage,
                    const string &debut = "", const string &fin = "") {
  if (titre.size() > longueur)
    throw invalid_argument("la longueur de 'titre' doit etre plus grande que 'longueur'");
  size_t a_remplire = longueur - titre.size();
  size_t avant_text = a_remplire / 2;
  size_t apres_text = a_remplire - avant_text;
  afficher_ligne_vertical(avant_text, remplissage, debut);
  cout << titre;
  afficher_ligne_vertical(apres_text, remplissage, "", fin);
}

void Menu::ajouter_bouton(const Bouton &bouton) { boutons.push_back(bouton); }

Menu &Menu::operator<<(const Bouton &bouton) {
  ajouter_bouton(bouton);
  return *this;
}

void Menu::afficher(Taille2D taille) const {}