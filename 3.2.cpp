#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

struct Position {
  int x;
  int y;

  bool operator==(const Position &other) const {
    return x == other.x && y == other.y;
  }

  std::string toString() const {
    return "x: " + std::to_string(x) + ", y: " + std::to_string(y);
  }
};

bool checkSquare(const Position& topLeft, const int length, const int rotation, const std::vector<Position> &trees)  {
  Position topRight = {
    topLeft.x + length - rotation,
    topLeft.y + rotation
  };
  if (std::find(trees.begin(), trees.end(), topRight) == trees.end()) {
    return false;
  }

  Position bottomLeft = {
    topLeft.x - rotation,
    topLeft.y + length - rotation
  };
  if (std::find(trees.begin(), trees.end(), bottomLeft) == trees.end()) {
    return false;
  }

  Position bottomRight = {
    topRight.x - rotation,
    topLeft.y + length
  };
  if (std::find(trees.begin(), trees.end(), bottomRight) == trees.end()) {
    return false;
  }

  return true;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    return 0;
  }

  std::ifstream fileStream(argv[1]);
  if (fileStream.is_open()) {
    int squareLength = 0;
    std::vector<Position> trees;

    int currentLine = 0;
    std::string fileStreamLine;
    while (std::getline(fileStream, fileStreamLine)) {
      if (squareLength == 0) {
        squareLength = fileStreamLine.length();
      }

      for (size_t i = 0; i < fileStreamLine.length(); i++) {
        if (fileStreamLine.at(i) == '#') {
          trees.push_back({(int)i, currentLine});
        }
      }

      currentLine++;
    }

    int count = 0;
    for (const Position &position: trees) {
      for (int length = 1; length < squareLength; length++)
      {
        for (int rotation = 0; rotation < length; rotation++) {
          if (checkSquare(position, length, rotation, trees)) {
            count++;
          }
        }
      }
    }

    std::cout << count << std::endl;
  }

  return 0;
}