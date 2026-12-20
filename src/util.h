#ifndef UTIL_H
#define UTIL_H

#include <string>

char getch();

void trim(std::string &str);

void quitter(const std::string &message, const int &code = 1);

#endif
