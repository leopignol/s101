
#include <sys/ioctl.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

#include <algorithm>
#include <iostream>
#include <string>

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

void trim(std::string &str) {
  str.erase(str.begin(), std::find_if(str.begin(), str.end(), [](unsigned char ch) { return !std::isspace(ch); }));
  str.erase(std::find_if(str.rbegin(), str.rend(), [](unsigned char ch) { return !std::isspace(ch); }).base(),
            str.end());
}

void quitter(const std::string &message, const int &code) {
  std::cerr << message << std::endl;
  exit(code);
}
