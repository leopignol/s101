#include "yaml.hpp"
#include "util.h"

#include <algorithm>
#include <fstream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace YAML {
  // Value

  void Value::set_map_value(const std::string &key, std::shared_ptr<Value> value) {
    type = MAP;
    valeur_map.insert_or_assign(key, value);
  }

  // Parser

  std::string Parser::trim(const std::string &str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos)
      return "";
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
  }

  size_t Parser::indentation(const std::string &line) {
    size_t indent = 0;
    for (char c : line) {
      if (c == ' ')
        ++indent;
      else if (c == '\t')
        indent += 2;
      else
        break;
    }
    return indent;
  }

  bool Parser::est_vide(const std::string &line) { return trim(line).empty(); }

  std::shared_ptr<Value> Parser::parse_string_multiligne(int base_indent) {
    std::string result;
    ligne_actuelle++; // Passe le '|'

    while (ligne_actuelle < lignes.size()) {
      std::string line = lignes[ligne_actuelle];

      if (est_vide(line)) {
        ligne_actuelle++;
        continue;
      }

      int indent = indentation(line);
      if (indent <= base_indent)
        break;

      // Retire base_indent + 2 espaces
      int content_start   = std::min(indent, base_indent + 2);
      std::string content = line.substr(content_start);

      if (!result.empty())
        result += "\n";
      result += content;

      ligne_actuelle++;
    }

    return std::make_shared<Value>(result);
  }

  std::shared_ptr<Value> Parser::parse_map(int base_indent) {
    auto map_value = std::make_shared<Value>();

    while (ligne_actuelle < lignes.size()) {
      std::string line = lignes[ligne_actuelle];

      if (est_vide(line)) {
        ligne_actuelle++;
        continue;
      }

      int indent = indentation(line);
      if (indent < base_indent)
        break;

      if (indent > base_indent) {
        // Au cas-où
        ligne_actuelle++;
        continue;
      }

      std::string trimmed = trim(line);
      size_t colon_pos    = trimmed.find(':');

      if (colon_pos == std::string::npos) {
        ligne_actuelle++;
        continue;
      }

      std::string key        = trim(trimmed.substr(0, colon_pos));
      std::string value_part = trim(trimmed.substr(colon_pos + 1));

      std::shared_ptr<Value> value;

      if (value_part == "|") {
        // string multiligne
        value = parse_string_multiligne(base_indent);
      } else if (value_part.empty()) {
        // Map nestée
        ligne_actuelle++;
        if (ligne_actuelle < lignes.size()) {
          int next_indent = indentation(lignes[ligne_actuelle]);
          if (next_indent > base_indent)
            value = parse_map(next_indent);
          else
            value = std::make_shared<Value>("");
        } else
          value = std::make_shared<Value>("");
      } else {
        // String simple
        value = std::make_shared<Value>(value_part);
        ligne_actuelle++;
      }

      map_value->set_map_value(key, value);
    }

    return map_value;
  }

  std::shared_ptr<Value> Parser::parse(const char *nom_fichier) {
    lignes.clear();
    ligne_actuelle = 0;

    std::ifstream entree(nom_fichier);
    if (!entree.is_open())
      quitter("Le fichier \"" + std::string(nom_fichier) + "\" n'existe pas !");
    std::string line;
    while (std::getline(entree, line))
      lignes.push_back(line);
    entree.close();

    // Passe la ligne d'initialisation
    if (!lignes.empty() && trim(lignes[0]) == "---")
      ligne_actuelle = 1;

    // Trouve première ligne non vide pour indentation de base
    int indentation_base = 0;
    for (size_t i = ligne_actuelle; i < lignes.size(); i++) {
      if (!est_vide(lignes[i])) {
        indentation_base = indentation(lignes[i]);
        ligne_actuelle   = i;
        break;
      }
    }

    return parse_map(indentation_base);
  }
} // namespace YAML
