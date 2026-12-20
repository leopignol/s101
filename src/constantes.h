#ifndef CONSTANTES_H
#define CONSTANTES_H

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

constexpr char kJoueur  = 'X';
constexpr char kDrapeau = 'O';
constexpr char kGarde   = 'M';
constexpr char kMur     = '#';
constexpr char kVide    = ' ';

constexpr uint8_t kReset   = 0;
constexpr uint8_t kNoir    = 30;
constexpr uint8_t kRouge   = 31;
constexpr uint8_t kVert    = 32;
constexpr uint8_t kJaune   = 33;
constexpr uint8_t kBleu    = 34;
constexpr uint8_t kMagenta = 35;
constexpr uint8_t kCyan    = 36;
constexpr uint8_t kBlanc   = 37;

constexpr char k1Haut   = 'z';
constexpr char k1Droite = 'd';
constexpr char k1Bas    = 's';
constexpr char k1Gauche = 'q';

constexpr char k2Haut   = 'i';
constexpr char k2Droite = 'l';
constexpr char k2Bas    = 'k';
constexpr char k2Gauche = 'j';

constexpr char kValider = '\n'; //<    <!> pas testé <!>

const std::unordered_map<uint8_t, const std::string_view> kDirections = {
    // Ordre: HAUT-BAS-GAUCHE-DROITE
    {0b0001, "\u2579"}, {0b0010, "\u257B"}, {0b0011, "\u2503"}, {0b0100, "\u2578"}, {0b0101, "\u251B"},
    {0b0110, "\u2513"}, {0b0111, "\u252B"}, {0b1000, "\u257A"}, {0b1001, "\u2517"}, {0b1010, "\u250F"},
    {0b1011, "\u2523"}, {0b1100, "\u2501"}, {0b1101, "\u253B"}, {0b1110, "\u2533"}, {0b1111, "\u254B"}};

const std::unordered_map<char, uint8_t> couleurs = {{kDrapeau, kVert}, {kMur, kMagenta}, {kGarde, kJaune}};

const std::unordered_set<char> franchissable = {kVide, kDrapeau};

#endif
