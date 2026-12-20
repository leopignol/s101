#include "affichage.h"
#include "constantes.h"
#include "hash.hpp"
#include "labyrinthe.h"
#include "types.h"
#include "ui.hpp"
#include "yaml.hpp"

#include <sys/ioctl.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using std::cin, std::cout, std::cerr, std::endl, std::string, std::vector;

char getch() {
  char buf = 0;
  struct termios old_tio, new_tio;

  tcgetattr(STDIN_FILENO, &old_tio);
  new_tio = old_tio;
  new_tio.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);

  read(STDIN_FILENO, &buf, 1);

  tcsetattr(STDIN_FILENO, TCSANOW, &old_tio);

  return buf;
}

void trim(string &s) {
  s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) { return !std::isspace(ch); }));
  s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !std::isspace(ch); }).base(), s.end());
}

void init_jeu_fichier(char *nom_fichier, Monde &monde) {
  YAML::Parser parser;
  auto fichier = parser.parse(nom_fichier);

  size_t nb_lignes, nb_colonnes;
  Position2D joueur_1, joueur_2, drapeau;
  vector<string> matrice_str;

  // deux_joueurs DOIT être confirmé avant tout le reste
  if (fichier->valeur_map.contains("deux_joueurs")) {
    auto val = fichier->valeur_map.at("deux_joueurs");
    if (val->type != YAML::STRING) {
      cerr << "'deux_joueurs' devrait être une string !" << endl;
      exit(1);
    }

    switch (hash_str(val->valeur_string)) {
    case "true"_h:
      monde.deux_joueurs = true;
      break;
    case "false"_h:
      monde.deux_joueurs = false;
      break;
    default:
      cerr << "'deux_joueurs' devrait être un booléen !" << endl;
      exit(1);
    }
  }

  for (auto entry : fichier->valeur_map) {
    switch (hash_str(entry.first)) {
    case "grille"_h: {
      if (entry.second->type != YAML::STRING) {
        cerr << "'grille' devrait être une string !" << endl;
        exit(1);
      }

      matrice_str.resize(1);
      string grille = entry.second->valeur_string;
      for (size_t i = 0; i < grille.size(); ++i) {
        const char &c = grille[i];
        if (c == '\n')
          matrice_str.push_back({});
        else
          matrice_str[matrice_str.size() - 1].push_back(c);
      }

      break;
    }

    case "nb_lignes"_h:
      if (entry.second->type != YAML::STRING) {
        cerr << "'nb_lignes' devrait être une string !" << endl;
        exit(1);
      }
      try {
        nb_lignes = std::stoul(entry.second->valeur_string);
      } catch (int _) {
        cout << "'nb_lignes' devrait être un 'size_t' !";
        exit(1);
      }
      break;

    case "nb_colonnes"_h:
      if (entry.second->type != YAML::STRING) {
        cerr << "'nb_colonnes' devrait être une string !" << endl;
        exit(1);
      }
      try {
        nb_colonnes = std::stoul(entry.second->valeur_string);
      } catch (int _) {
        cout << "'nbcolonnes' devrait être un 'size_t' !";
        exit(1);
      }
      break;

    case "joueur"_h: {
      if (monde.deux_joueurs) {
        cerr << "'joueur' ne peut pas être utilisé en mode deux joueurs ! Utilisez 'joueur_1' et 'joueur_2'." << endl;
        exit(1);
      }
      if (entry.second->type != YAML::MAP) {
        cerr << "'joueur' devrait être une map !" << endl;
        exit(1);
      }

      for (auto entree_joueur : entry.second->valeur_map) {
        string clef = entree_joueur.first;
        auto valeur = entree_joueur.second;

        switch (hash_str(clef)) {
        case "ordonnee"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'joueur.ordonnee' devrait être une string !" << endl;
            exit(1);
          }

          try {
            joueur_1.ordonnee = std::stoul(valeur->valeur_string);
          } catch (int _) {
            cout << "'joueur.ordonnee' devrait être un 'size_t' !";
            exit(1);
          }
          break;
        case "abscisse"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'joueur.abscisse' devrait être une string !" << endl;
            exit(1);
          }

          try {
            joueur_1.abscisse = std::stoul(valeur->valeur_string);
          } catch (int _) {
            cout << "'joueur.abscisse' devrait être un 'size_t' !";
            exit(1);
          }
          break;
        }
      }

      break;
    }
    case "joueur_1"_h: {
      if (!monde.deux_joueurs) {
        cerr << "'joueur_1' ne peut pas être utilisé en mode deux joueurs ! Utilisez 'joueur'." << endl;
        exit(1);
      }
      if (entry.second->type != YAML::MAP) {
        cerr << "'joueur_1' devrait être une map !" << endl;
        exit(1);
      }

      for (auto entree_joueur : entry.second->valeur_map) {
        string clef = entree_joueur.first;
        auto valeur = entree_joueur.second;

        switch (hash_str(clef)) {
        case "ordonnee"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'joueur_1.ordonnee' devrait être une string !" << endl;
            exit(1);
          }

          try {
            joueur_1.ordonnee = std::stoul(valeur->valeur_string);
          } catch (int _) {
            cout << "'joueur_1.ordonnee' devrait être un 'size_t' !";
            exit(1);
          }
          break;
        case "abscisse"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'joueur_1.abscisse' devrait être une string !" << endl;
            exit(1);
          }

          try {
            joueur_1.abscisse = std::stoul(valeur->valeur_string);
          } catch (int _) {
            cout << "'joueur_1.abscisse' devrait être un 'size_t' !";
            exit(1);
          }
          break;
        }
      }

      break;
    }
    case "joueur_2"_h: {
      if (!monde.deux_joueurs) {
        cerr << "'joueur_2' ne peut pas être utilisé en mode deux joueurs ! Utilisez 'joueur'." << endl;
        exit(1);
      }
      if (entry.second->type != YAML::MAP) {
        cerr << "'joueur_2' devrait être une map !" << endl;
        exit(1);
      }

      for (auto entree_joueur : entry.second->valeur_map) {
        string clef = entree_joueur.first;
        auto valeur = entree_joueur.second;

        switch (hash_str(clef)) {
        case "ordonnee"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'joueur_2.ordonnee' devrait être une string !" << endl;
            exit(1);
          }

          try {
            joueur_2.ordonnee = std::stoul(valeur->valeur_string);
          } catch (int _) {
            cout << "'joueur_2.ordonnee' devrait être un 'size_t' !";
            exit(1);
          }
          break;
        case "abscisse"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'joueur_2.abscisse' devrait être une string !" << endl;
            exit(1);
          }

          try {
            joueur_2.abscisse = std::stoul(valeur->valeur_string);
          } catch (int _) {
            cout << "'joueur_2.abscisse' devrait être un 'size_t' !";
            exit(1);
          }
          break;
        }
      }

      break;
    }

    case "drapeau"_h: {
      if (entry.second->type != YAML::MAP) {
        cerr << "'drapeau' devrait être une map !" << endl;
        exit(1);
      }

      for (auto entree_drapeau : entry.second->valeur_map) {
        string clef = entree_drapeau.first;
        auto valeur = entree_drapeau.second;

        switch (hash_str(clef)) {
        case "ordonnee"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'drapeau.ordonnee' devrait être une string !" << endl;
            exit(1);
          }

          try {
            drapeau.ordonnee = std::stoul(valeur->valeur_string);
          } catch (int _) {
            cout << "'drapeau.ordonnee' devrait être un 'size_t' !";
            exit(1);
          }
          break;
        case "abscisse"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'drapeau.abscisse' devrait être une string !" << endl;
            exit(1);
          }

          try {
            drapeau.abscisse = std::stoul(valeur->valeur_string);
          } catch (int _) {
            cout << "'drapeau.abscisse' devrait être un 'size_t' !";
            exit(1);
          }
          break;
        }
      }

      break;
    }

    case "parametres"_h: {
      if (entry.second->type != YAML::MAP) {
        cerr << "'parametres' devrait être une map !" << endl;
        exit(1);
      }

      for (auto entree_parametres : entry.second->valeur_map) {
        string clef = entree_parametres.first;
        auto valeur = entree_parametres.second;

        cout << "parametres." << clef << ": " << valeur->valeur_string << endl;

        switch (hash_str(clef)) {
        case "type_jeu"_h: {
          if (valeur->type != YAML::STRING) {
            cerr << "'parametres.type_jeu' devrait être une string !" << endl;
            exit(1);
          }

          string valeur_low;
          for (const char &c : valeur->valeur_string)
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
            cerr << "'parametres.type_jeu' devrait être un de : 'Normal', 'Fog of War', 'Aveugle' !" << endl;
            exit(1);
          }

          break;
        }
        case "rayon"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'parametres.rayon' devrait être une string !" << endl;
            exit(1);
          }

          try {
            monde.parametres.rayon = std::stoul(valeur->valeur_string);
          } catch (int _) {
            cout << "'parametres.rayon' devrait être un 'size_t' !";
            exit(1);
          }
          break;
        case "duree_cycle"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'parametres.duree_cycle' devrait être une string !" << endl;
            exit(1);
          }

          try {
            monde.parametres.duree_cycle = std::stoul(valeur->valeur_string);
          } catch (int _) {
            cout << "'parametres.duree_cycle' devrait être un 'size_t' !";
            exit(1);
          }
          break;
        case "force_ASCII"_h:
          if (valeur->type != YAML::STRING) {
            cerr << "'parametres.force_ASCII' devrait être une string !" << endl;
            exit(1);
          }

          switch (hash_str(valeur->valeur_string)) {
          case "true"_h:
            monde.parametres.force_ASCII = true;
            break;
          case "false"_h:
            monde.parametres.force_ASCII = false;
            break;
          default:
            cerr << "'parametres.force_ASCII' devrait être un booléen !" << endl;
            exit(1);
          }
        }
      }

      break;
    }
    }
  }

  if (matrice_str.empty()) {
    cerr << "Aucune grille n'a été fournie !" << endl;
    exit(1);
  }

  if (matrice_str.size() != nb_lignes) {
    cerr << "'nb_lignes' ne colle pas avec la grille fournie !" << endl;
    exit(1);
  }

  bool lignes_ok = std::all_of(matrice_str.begin(), matrice_str.end(),
                               [nb_colonnes](string ligne) { return ligne.size() == nb_colonnes; });
  if (!lignes_ok) {
    cerr << "'nb_colonnes' ne colle pas avec la grille fournie !" << endl;
    exit(1);
  }

  if (joueur_1.abscisse >= nb_colonnes || joueur_1.ordonnee >= nb_lignes) {
    cerr << "Le joueur ne peut pas être en dehors de la grille !" << endl;
    exit(1);
  }
  if (drapeau.abscisse >= nb_colonnes || drapeau.ordonnee >= nb_lignes) {
    cerr << "Le drapeau ne peut pas être en dehors de la grille !" << endl;
    exit(1);
  }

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
        cout << "Bravo ! Le joueur 1 a gagné après " << monde.nb_coups << " coups." << endl;
      else
        cout << "Bravo ! Vous avez gagné après " << monde.nb_coups << " coups." << endl;
      break;
    }
    if (monde.joueur_2 == monde.drapeau) {
      cout << "Bravo ! Le joueur 2 a gagné après " << monde.nb_coups << " coups." << endl;
      break;
    }
  }
}
