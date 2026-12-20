#ifndef YAML_HPP
#define YAML_HPP

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace YAML {
  enum Type { STRING, MAP };
  class Value {
  public:
    Type type;
    std::string valeur_string;
    std::unordered_map<std::string, std::shared_ptr<Value>> valeur_map;

    Value() : type(STRING) {}
    Value(const std::string &s) : type(STRING), valeur_string(s) {}

    void set_map_value(const std::string &key, std::shared_ptr<Value> value);
  };

  class Parser {
  private:
    std::vector<std::string> lignes;
    size_t ligne_actuelle = 0;

    std::string trim(const std::string &str);

    size_t indentation(const std::string &line);

    bool est_vide(const std::string &line);

    std::shared_ptr<Value> parse_string_multiligne(int base_indent);

    std::shared_ptr<Value> parse_map(int base_indent);

  public:
    std::shared_ptr<Value> parse(const char *nom_fichier);
  };
} // namespace YAML

#endif
