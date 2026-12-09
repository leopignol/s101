/*
  Implémentation originale,
  à supprimer
*/

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <random>
#include <stack>
#include <stdio.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
#include <vector>

using namespace std;

enum Symbol { PLAYER1 = 'X', FLAG = '0', WALL = '#', EMPTY = ' ' };

typedef vector<Symbol> line_t;
typedef vector<line_t> matrix_t;

struct Position {
  size_t y;
  size_t x;
};

enum Color {
  RESET   = 0,
  NOIR    = 30,
  ROUGE   = 31,
  VERT    = 32,
  JAUNE   = 33,
  BLEU    = 34,
  MAGENTA = 35,
  CUAN    = 36
};

enum Keybind { UP = 'z', LEFT = 'q', DOWN = 's', RIGHT = 'd' };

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

void checkMatrix(const matrix_t &matrix) {
  if (matrix.size() == 0) {
    cerr << "Matrix " << &matrix << " not initialized" << endl;
    exit(1);
  }
}

void logMatrix(const matrix_t &matrix, const Position &playerPos,
               const Position &flagPos) {
  checkMatrix(matrix);
  cout << "----------------" << endl;
  cout << "Matrix:" << endl;
  cout << "  Width: " << matrix[0].size() << endl;
  cout << "  Height: " << matrix.size() << endl;
  cout << "Player Position:" << endl;
  cout << "  x: " << playerPos.y << endl;
  cout << "  y: " << playerPos.x << endl;
  cout << "Flag Position:" << endl;
  cout << "  x: " << flagPos.y << endl;
  cout << "  y: " << flagPos.x << endl;
  cout << "----------------" << endl;
}

void clearScreen() { cout << "\033[H\033[2J"; }

void bgColor(const Color &color) {
  cout << "\033[" << color + (color == RESET ? 0 : 10) << "m";
}
void fgColor(const Color &color) { cout << "\033[" << color << "m"; }

bool isValid(int x, int y, size_t nbLignes, size_t nbColonnes) {
  return (x > 0 && x < static_cast<int>(nbLignes) - 1 && y > 0 &&
          y < static_cast<int>(nbColonnes) - 1);
}

void initMatrix(matrix_t &matrix, size_t lineCount, size_t columnCount,
                Position &playerPos, Position &flagPos) {
  matrix.assign(lineCount, line_t(columnCount, Symbol::WALL));

  random_device device;
  mt19937 engine(device());

  const int deltaX[4] = {-2, 2, 0, 0};
  const int deltaY[4] = {0, 0, -2, 2};

  Position start           = {1, 1};
  matrix[start.x][start.y] = Symbol::EMPTY;

  stack<Position> pile;
  pile.push(start);

  while (!pile.empty()) {
    Position current       = pile.top();
    vector<int> directions = {0, 1, 2, 3};
    shuffle(directions.begin(), directions.end(), engine);

    bool moved = false;

    for (int dir : directions) {
      int newX = static_cast<int>(current.x) + deltaX[dir];
      int newY = static_cast<int>(current.y) + deltaY[dir];

      if (isValid(newX, newY, lineCount, columnCount) &&
          matrix[newX][newY] == Symbol::WALL) {
        size_t wallX =
            static_cast<size_t>(static_cast<int>(current.x) + deltaX[dir] / 2);
        size_t wallY =
            static_cast<size_t>(static_cast<int>(current.y) + deltaY[dir] / 2);

        matrix[wallX][wallY] = Symbol::EMPTY;

        Position next = {static_cast<size_t>(newY), static_cast<size_t>(newX)};
        matrix[next.x][next.y] = Symbol::EMPTY;

        pile.push(next);
        moved = true;
        break;
      }
    }

    if (!moved)
      pile.pop();
  }

  matrix[0][1] = Symbol::PLAYER1;
  playerPos    = {0, 1};

  for (size_t col = columnCount - 2; col >= 1; --col) {
    if (matrix[lineCount - 2][col] != Symbol::EMPTY)
      continue;

    matrix[lineCount - 1][col] = Symbol::FLAG;
    flagPos                    = {lineCount - 1, col};
    break;
  }
}

void displayMatrix(const matrix_t &matrix) {
  checkMatrix(matrix);

  for (line_t line : matrix) {
    for (Symbol symbol : line) {
      switch (symbol) {
      case WALL:
        fgColor(MAGENTA);
        // cout << (char)symbol;
        cout << "\u2588";
        fgColor(RESET);
        break;
      default:
        cout << (char)symbol;
        break;
      }
    }
    cout << endl;
  }
}

void updateDisplay(const matrix_t &matrix) {
  clearScreen();

  cout << "Capture the flag" << endl;
  cout << "How to move:" << endl;
  cout << "  Up:    " << (char)UP << endl;
  cout << "  Down:  " << (char)DOWN << endl;
  cout << "  Left:  " << (char)LEFT << endl;
  cout << "  Right: " << (char)RIGHT << endl;
  cout << "Exit with '!'" << endl;
  cout << endl;

  displayMatrix(matrix);
}

void movePawn(matrix_t &matrix, char raw_direction, Position &Position,
              ushort &moveCount) {
  checkMatrix(matrix);

  Keybind direction;

  switch (raw_direction) {
  case 'z':
  case 'Z':
    direction = UP;
    break;
  case 'q':
  case 'Q':
    direction = LEFT;
    break;
  case 's':
  case 'S':
    direction = DOWN;
    break;
  case 'd':
  case 'D':
    direction = RIGHT;
    break;
  default:
    cerr << "Unknown input '" << raw_direction << "' (" << (int)raw_direction
         << ")" << endl;
    exit(1);
    break;
  }

  Symbol pawn;

  switch (direction) {
  case UP:
    if (Position.y == 0)
      return;
    if (matrix[Position.y - 1][Position.x] == Symbol::WALL)
      return;

    pawn                               = matrix[Position.y][Position.x];
    matrix[Position.y][Position.x]     = Symbol::EMPTY;
    matrix[Position.y - 1][Position.x] = pawn;
    --Position.y;

    break;

  case LEFT:
    if (Position.x == 0)
      return;
    if (matrix[Position.y][Position.x - 1] == Symbol::WALL)
      return;

    pawn                               = matrix[Position.y][Position.x];
    matrix[Position.y][Position.x]     = Symbol::EMPTY;
    matrix[Position.y][Position.x - 1] = pawn;
    --Position.x;

    break;

  case DOWN:
    if (Position.y == matrix.size() - 1)
      return;
    if (matrix[Position.y + 1][Position.x] == Symbol::WALL)
      return;

    pawn                               = matrix[Position.y][Position.x];
    matrix[Position.y][Position.x]     = Symbol::EMPTY;
    matrix[Position.y + 1][Position.x] = pawn;
    ++Position.y;

    break;

  case RIGHT:
    if (Position.x == matrix[0].size() - 1)
      return;
    if (matrix[Position.y][Position.x + 1] == Symbol::WALL)
      return;

    pawn                               = matrix[Position.y][Position.x];
    matrix[Position.y][Position.x]     = Symbol::EMPTY;
    matrix[Position.y][Position.x + 1] = pawn;
    ++Position.x;

    break;
  }

  ++moveCount;
}

void ppal();

int main() {
  matrix_t matrix;
  Position playerPos;
  Position flagPos;
  ushort moveCount = 0;

  size_t lineCount;
  size_t columnCount;

  cout << "Enter line count (>= 5, 0 for auto) : ";
  cin >> lineCount;
  if (lineCount == 0) {
    struct winsize terminal;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal);

    lineCount   = (size_t)terminal.ws_row - 8 - 1;
    columnCount = (size_t)terminal.ws_col - 1;

    if (lineCount % 2 == 0)
      --lineCount;
    if (columnCount % 2 == 0)
      --columnCount;
  } else {
    if (lineCount < 5)
      lineCount = 5;
    if (lineCount % 2 == 0)
      cout << "(Ajusted to " << ++lineCount << " for regularization)" << endl;

    cout << "Enter column count (>= 5) : ";
    cin >> columnCount;

    if (columnCount < 5)
      columnCount = 5;
    if (columnCount % 2 == 0)
      cout << "(Ajusted to " << ++columnCount << " for regularization)" << endl;
  }

  cout << "Creating " << lineCount << "x" << columnCount << " matrix." << endl;
  cout << "Press any key to continue" << endl;
  getch();

  initMatrix(matrix, lineCount, columnCount, playerPos, flagPos);
  updateDisplay(matrix);

  char c;
  while (true) {
    c = getch();

    if (isspace(c))
      continue;

    if (c == '!') {
      cout << "Too bad! You gave up after " << (unsigned)moveCount << " moves."
           << endl;
      break;
    }

    movePawn(matrix, c, playerPos, moveCount);
    updateDisplay(matrix);

    if (playerPos.y == flagPos.y && playerPos.x == flagPos.x) {
      cout << "Contratulations! You won after " << (unsigned)moveCount
           << " moves." << endl;
      break;
    }
  }

  return 0;
}
