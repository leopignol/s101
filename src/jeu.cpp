#include "affichage.h"
#include "constantes.h"
#include "hash.hpp"
#include "labyrinthe.h"
#include "types.h"
#include "ui.hpp"
#include "util.h"
#include "yaml.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using std::cin, std::cout, std::cerr, std::endl, std::string, std::vector;

void parse_fichier_deux_joueurs(const std::shared_ptr<YAML::Value> &fichier, Monde &monde) {
  auto val = fichier->valeur_map.at("deux_joueurs");
  if (val->type != YAML::STRING)
    quitter("'deux_joueurs' devrait être une string !");

  switch (hash_str(val->valeur_string)) {
  case "true"_h:
    monde.deux_joueurs = true;
    break;
  case "false"_h:
    monde.deux_joueurs = false;
    break;
  default:
    quitter("'deux_joueurs' devrait être un booléen !");
  }
}

void parse_fichier_grille(const std::shared_ptr<YAML::Value> &entree, vector<string> &matrice_str) {
  if (entree->type != YAML::STRING)
    quitter("'grille' devrait être une string !");

  matrice_str.clear();
  matrice_str.resize(1);
  string grille = entree->valeur_string;
  for (size_t i = 0; i < grille.size(); ++i) {
    const char &c = grille[i];
    if (c == '\n')
      matrice_str.push_back({});
    else
      matrice_str[matrice_str.size() - 1].push_back(c);
  }
}

void parse_fichier_nb_lignes(const std::shared_ptr<YAML::Value> &entree, size_t &nb_lignes) {
  if (entree->type != YAML::STRING)
    quitter("'nb_lignes' devrait être une string !");

  try {
    nb_lignes = std::stoul(entree->valeur_string);
  } catch (int _) {
    quitter("'nb_lignes' devrait être un 'size_t' !");
  }
}

void parse_fichier_nb_colonnes(const std::shared_ptr<YAML::Value> &entree, size_t &nb_colonnes) {
  if (entree->type != YAML::STRING)
    quitter("'nb_colonnes' devrait être une string !");

  try {
    nb_colonnes = std::stoul(entree->valeur_string);
  } catch (int _) {
    quitter("'nbcolonnes' devrait être un 'size_t' !");
  }
}

void parse_fichier_joueur(const std::shared_ptr<YAML::Value> &entree, const string &nom, Monde &monde,
                          Position2D &joueur, uint8_t &couleur) {
  if (monde.deux_joueurs)
    quitter("'" + nom + "' ne peut pas être utilisé en mode deux joueurs ! Utilisez 'joueur_1' et 'joueur_2'.");

  if (entree->type != YAML::MAP)
    quitter("'" + nom + "' devrait être une map !");

  for (auto entree_joueur : entree->valeur_map) {
    string clef = entree_joueur.first;
    auto valeur = entree_joueur.second;

    switch (hash_str(clef)) {
    case "ordonnee"_h:
      if (valeur->type != YAML::STRING)
        quitter("'" + nom + ".ordonnee' devrait être une string !");

      try {
        joueur.ordonnee = std::stoul(valeur->valeur_string);
      } catch (int _) {
        quitter("'" + nom + ".ordonnee' devrait être un 'size_t' !");
      }
      break;
    case "abscisse"_h:
      if (valeur->type != YAML::STRING)
        quitter("'" + nom + ".abscisse' devrait être une string !");

      try {
        joueur.abscisse = std::stoul(valeur->valeur_string);
      } catch (int _) {
        quitter("'" + nom + ".abscisse' devrait être un 'size_t' !");
      }
      break;
    case "couleur"_h:
      if (valeur->type != YAML::STRING)
        quitter("'" + nom + ".couleur' devrait être une string !");

      string valeur_low;
      for (const char &c : valeur->valeur_string)
        valeur_low.push_back(tolower(c));

      switch (hash_str(valeur_low)) {
      case "noir"_h:
        monde.parametres.couleur_joueur_1 = kNoir;
        break;
      case "rouge"_h:
        couleur = kRouge;
        break;
      case "vert"_h:
        couleur = kVert;
        break;
      case "jaune"_h:
        couleur = kJaune;
        break;
      case "bleu"_h:
        couleur = kBleu;
        break;
      case "magenta"_h:
        couleur = kMagenta;
        break;
      case "cyan"_h:
        couleur = kCyan;
        break;
      case "blanc"_h:
        couleur = kBlanc;
        break;
      default:
        quitter(
            "'" + nom +
            ".couleur' devrait être un de : 'Noir', 'Rouge', 'Vert', 'Jaune', 'Bleu', 'Magenta', 'Cyan', 'Blanc' !");
      }
      break;
    }
  }
}

void parse_fichier_parametres_type_jeu(const std::shared_ptr<YAML::Value> &entree, Monde &monde) {
  if (entree->type != YAML::STRING)
    quitter("'parametres.type_jeu' devrait être une string !");

  string valeur_low;
  for (const char &c : entree->valeur_string)
    valeur_low.push_back(tolower(c));

  switch (hash_str(valeur_low)) {
  case "normal"_h:
    monde.parametres.type_jeu = TypeJeu::NORMAL;
    break;
  case "fog of war"_h:
    monde.parametres.type_jeu = TypeJeu::FOG_OF_WAR;
    break;
  case "aveugle"_h:
    monde.parametres.type_jeu = TypeJeu::AVEUGLE;
    break;
  default:
    quitter("'parametres.type_jeu' devrait être un de : 'Normal', 'Fog of War', 'Aveugle' !");
  }
}

void parse_fichier_parametres_rayon(const std::shared_ptr<YAML::Value> &entree, Monde &monde) {
  if (entree->type != YAML::STRING)
    quitter("'parametres.rayon' devrait être une string !");

  try {
    monde.parametres.rayon = std::stoul(entree->valeur_string);
  } catch (int _) {
    quitter("'parametres.rayon' devrait être un 'size_t' !");
  }
}

void parse_fichier_parametres_duree_cycle(const std::shared_ptr<YAML::Value> &entree, Monde &monde) {
  if (entree->type != YAML::STRING)
    quitter("'parametres.duree_cycle' devrait être une string !");

  try {
    monde.parametres.duree_cycle = std::stoul(entree->valeur_string);
  } catch (int _) {
    quitter("'parametres.duree_cycle' devrait être un 'size_t' !");
  }
}

void parse_fichier_parametres_force_ASCII(const std::shared_ptr<YAML::Value> &entree, Monde &monde) {
  if (entree->type != YAML::STRING)
    quitter("'parametres.force_ASCII' devrait être une string !");

  switch (hash_str(entree->valeur_string)) {
  case "true"_h:
    monde.parametres.force_ASCII = true;
    break;
  case "false"_h:
    monde.parametres.force_ASCII = false;
    break;
  default:
    quitter("'parametres.force_ASCII' devrait être un booléen !");
  }
}

void parse_fichier_parametres(const std::shared_ptr<YAML::Value> &entree, Monde &monde) {
  if (entree->type != YAML::MAP)
    quitter("'parametres' devrait être une map !");

  for (auto entree_parametres : entree->valeur_map) {
    string clef = entree_parametres.first;
    auto valeur = entree_parametres.second;

    switch (hash_str(clef)) {
    case "type_jeu"_h:
      parse_fichier_parametres_type_jeu(entree_parametres.second, monde);
      break;
    case "rayon"_h:
      parse_fichier_parametres_rayon(entree_parametres.second, monde);
      break;
    case "duree_cycle"_h:
      parse_fichier_parametres_duree_cycle(entree_parametres.second, monde);
      break;
    case "force_ASCII"_h:
      parse_fichier_parametres_force_ASCII(entree_parametres.second, monde);
      break;
    }
  }
}

void init_jeu_fichier(char *nom_fichier, Monde &monde) {
  YAML::Parser parser;
  std::shared_ptr<YAML::Value> fichier = parser.parse(nom_fichier);

  size_t nb_lignes, nb_colonnes;
  Position2D joueur_1, joueur_2, drapeau;
  vector<string> matrice_str;

  // deux_joueurs DOIT être confirmé avant tout le reste
  if (fichier->valeur_map.contains("deux_joueurs"))
    parse_fichier_deux_joueurs(fichier, monde);

  for (auto entree : fichier->valeur_map) {
    switch (hash_str(entree.first)) {
    case "grille"_h:
      parse_fichier_grille(entree.second, matrice_str);
      break;

    case "nb_lignes"_h:
      parse_fichier_nb_lignes(entree.second, nb_lignes);
      break;

    case "nb_colonnes"_h:
      parse_fichier_nb_colonnes(entree.second, nb_colonnes);
      break;

    case "joueur"_h:
      parse_fichier_joueur(entree.second, "joueur", monde, joueur_1, monde.parametres.couleur_joueur_1);
      break;
    case "joueur_1"_h:
      parse_fichier_joueur(entree.second, "joueur_1", monde, joueur_1, monde.parametres.couleur_joueur_1);
      break;
    case "joueur_2"_h:
      parse_fichier_joueur(entree.second, "joueur_2", monde, joueur_2, monde.parametres.couleur_joueur_2);
      break;
    case "drapeau"_h:
      parse_fichier_joueur(entree.second, "drapeau", monde, drapeau, monde.parametres.couleur_drapeau);
      break;

    case "parametres"_h:
      parse_fichier_parametres(entree.second, monde);
      break;
    }
  }

  if (matrice_str.empty())
    quitter("Aucune grille n'a été fournie !");

  if (matrice_str.size() != nb_lignes)
    quitter("'nb_lignes' ne colle pas avec la grille fournie !");

  bool lignes_ok = std::all_of(matrice_str.begin(), matrice_str.end(),
                               [nb_colonnes](string ligne) { return ligne.size() == nb_colonnes; });
  if (!lignes_ok)
    quitter("'nb_colonnes' ne colle pas avec la grille fournie !");

  if (joueur_1.abscisse >= nb_colonnes || joueur_1.ordonnee >= nb_lignes)
    quitter("Le joueur ne peut pas être en dehors de la grille !");
  if (drapeau.abscisse >= nb_colonnes || drapeau.ordonnee >= nb_lignes)
    quitter("Le drapeau ne peut pas être en dehors de la grille !");

  monde.labyrinthe.assign(nb_lignes, ligne_t(nb_colonnes, kVide));
  monde.murs.assign(nb_lignes, ligne_t(nb_colonnes, kVide));
  for (size_t i = 0; i < matrice_str.size(); ++i) {
    string ligne = matrice_str[i];
    for (size_t j = 0; j < ligne.size(); ++j)
      monde.labyrinthe[i][j] = ligne[j];
  }

  monde.joueur_1 = joueur_1;
  if (monde.deux_joueurs)
    monde.joueur_2 = joueur_2;
  monde.drapeau = drapeau;

  monde.labyrinthe[monde.joueur_1.ordonnee][monde.joueur_1.abscisse] = kJoueur;
  monde.labyrinthe[monde.drapeau.ordonnee][monde.drapeau.abscisse]   = kDrapeau;

  precalcul_murs(monde);
}

void init_matrice(Monde &monde) {
  size_t nbLignes   = 0;
  size_t nbColonnes = 0;

  cout << "Entrez le nombre de lignes (>= 5, 0 pour auto) : ";
  cin >> nbLignes;
  if (nbLignes == 0) {
    Taille2D terminal = tailleTerminal();

    nbLignes   = terminal.hauteur - 7 - 1;
    nbColonnes = terminal.largeur - 1;

    if (nbLignes % 2 == 0)
      --nbLignes;
    if (nbColonnes % 2 == 0)
      --nbColonnes;
  } else {
    if (nbLignes < 5)
      nbLignes = 5;
    if (nbLignes % 2 == 0)
      cout << "(Ajustement a " << ++nbLignes << " lignes pour un cadre regulier)" << endl;

    cout << "Entrez le nombre de colonnes (>= 5) : ";
    cin >> nbColonnes;
    if (nbColonnes < 5)
      nbColonnes = 5;
    if (nbColonnes % 2 == 0)
      cout << "(Ajustement a " << ++nbColonnes << " colonnes pour un cadre regulier)" << endl;
  }

  generer_labyrinthe(monde, nbLignes, nbColonnes);
}

void mouvement(Monde &monde, const char &direction) {
  char jeton;
  ++monde.nb_coups;
  if (monde.nb_coups % monde.parametres.duree_cycle == 0)
    monde.cycle = (monde.cycle == Cycle::JOUR ? Cycle::NUIT : Cycle::JOUR);

  Position2D *position;
  switch (tolower(direction)) {
  case k1Haut:
  case k1Bas:
  case k1Gauche:
  case k1Droite:
    position = &monde.joueur_1;
    break;
  case k2Haut:
  case k2Bas:
  case k2Gauche:
  case k2Droite:
    position = &monde.joueur_2;
    break;
  default:
    return;
  }

  switch (tolower(direction)) {
  case k1Haut:
  case k2Haut:
    if (position->ordonnee == 0 ||
        !franchissable.contains(monde.labyrinthe[position->ordonnee - 1][position->abscisse])) {
      cout << '\a';
      fflush(stdin);
      return;
    }

    jeton = monde.labyrinthe[position->ordonnee][position->abscisse];

    monde.labyrinthe[position->ordonnee][position->abscisse]     = kVide;
    monde.labyrinthe[position->ordonnee - 1][position->abscisse] = jeton;
    --position->ordonnee;

    break;

  case k1Bas:
  case k2Bas:
    if (position->ordonnee == monde.labyrinthe.size() - 1 ||
        !franchissable.contains(monde.labyrinthe[position->ordonnee + 1][position->abscisse])) {
      cout << '\a';
      fflush(stdin);
      return;
    }

    jeton = monde.labyrinthe[position->ordonnee][position->abscisse];

    monde.labyrinthe[position->ordonnee][position->abscisse]     = kVide;
    monde.labyrinthe[position->ordonnee + 1][position->abscisse] = jeton;
    ++position->ordonnee;

    break;

  case k1Gauche:
  case k2Gauche:
    if (position->abscisse == 0 ||
        !franchissable.contains(monde.labyrinthe[position->ordonnee][position->abscisse - 1])) {
      cout << '\a';
      fflush(stdin);
      return;
    }

    jeton = monde.labyrinthe[position->ordonnee][position->abscisse];

    monde.labyrinthe[position->ordonnee][position->abscisse]     = kVide;
    monde.labyrinthe[position->ordonnee][position->abscisse - 1] = jeton;
    --position->abscisse;

    break;

  case k1Droite:
  case k2Droite:
    if (position->abscisse == monde.labyrinthe[0].size() - 1 ||
        !franchissable.contains(monde.labyrinthe[position->ordonnee][position->abscisse + 1])) {
      cout << '\a';
      fflush(stdin);
      return;
    }

    jeton = monde.labyrinthe[position->ordonnee][position->abscisse];

    monde.labyrinthe[position->ordonnee][position->abscisse]     = kVide;
    monde.labyrinthe[position->ordonnee][position->abscisse + 1] = jeton;
    ++position->abscisse;

    break;
  }
}

bool dans_cercle(Position2D a, Position2D b, size_t max) {
  size_t abscisse = (a.abscisse > b.abscisse) ? (a.abscisse - b.abscisse) : (b.abscisse - a.abscisse);
  size_t ordonnee = (a.ordonnee > b.ordonnee) ? (a.ordonnee - b.ordonnee) : (b.ordonnee - a.ordonnee);
  double distance = sqrt(pow((double)abscisse, 2) + pow((double)ordonnee, 2));

  return distance <= max;
}

void avancer_brouillard(Monde &monde) {
  for (size_t i = 0; i < monde.brouillard.size(); ++i) {
    for (size_t j = 0; j < monde.brouillard[i].size(); ++j) {
      if (dans_cercle(monde.joueur_1, {j, i}, monde.parametres.rayon) ||
          (monde.deux_joueurs && dans_cercle(monde.joueur_2, {j, i}, monde.parametres.rayon)) ||
          dans_cercle(monde.drapeau, {j, i}, monde.parametres.rayon))
        monde.brouillard[i][j] = false;
    }
  }
}

void ppal(Monde &monde) {
  monde.brouillard.assign(monde.labyrinthe.size(), vector<bool>(monde.labyrinthe[0].size(), true));
  avancer_brouillard(monde);
  afficher_jeu(monde);

  char action;
  while (true) {
    action = getch();

    if (action == '!') {
      if (monde.deux_joueurs)
        cout << "Dommage ! Vous avez abandonné après " << monde.nb_coups << " coups totaux." << endl;
      else
        cout << "Dommage ! Vous avez abandonné après " << monde.nb_coups << " coups." << endl;
      break;
    }

    mouvement(monde, action);
    avancer_brouillard(monde);
    afficher_jeu(monde);

    if (monde.joueur_1 == monde.drapeau) {
      if (monde.deux_joueurs)
        cout << "Bravo ! Le joueur 1 a gagné après " << monde.nb_coups << " coups totaux." << endl;
      else
        cout << "Bravo ! Vous avez gagné après " << monde.nb_coups << " coups." << endl;
      break;
    }
    if (monde.joueur_2 == monde.drapeau) {
      cout << "Bravo ! Le joueur 2 a gagné après " << monde.nb_coups << " coups totaux." << endl;
      break;
    }
  }
}
