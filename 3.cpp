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

struct Square {
  int x;
  int y;
  int length;

  std::vector<Position> getPositions() const {
    std::vector<Position> positions;
    positions.push_back({ x, y }); // top left
    positions.push_back({ x + length, y }); // top right
    positions.push_back({ x, y + length }); // bottom left
    positions.push_back({ x + length, y + length }); // bottom right
    return positions;
  }
};

Square getSquare(const Position &topLeft, const int length) {
  return { topLeft.x, topLeft.y, length };
}

int countSquares(const std::vector<Position> &treePositions, const int maxLength) {
  std::vector<Square> possibleSquares;
  std::vector<Square> validSquares;

  for (int length = 1; length < maxLength; length++)
  {
    for (const Position &treePosition : treePositions) {
      Square square = getSquare(treePosition, length);
      possibleSquares.push_back(square);
    }
  }

  for (const Square &square : possibleSquares) {
    std::vector<Position> squarePositions = square.getPositions();
    
    bool isValidSquare = true;
    for (const Position &squarePosition : squarePositions) {
      if (std::find(treePositions.begin(), treePositions.end(), squarePosition) == treePositions.end()) {
        isValidSquare = false;
        break;
      }
    }

    if (isValidSquare) {
      validSquares.push_back(square);
    }
  }

  return validSquares.size();
}

int main(int argc, char **argv) {
  if (argc != 2) {
    return 0;
  }

  std::ifstream fileStream(argv[1]);
  if (fileStream.is_open()) {
    int squareLength = 0;
    std::vector<Position> treePositions;

    int currentLine = 0;
    std::string fileStreamLine;
    while (std::getline(fileStream, fileStreamLine)) {
      if (squareLength == 0) {
        squareLength = fileStreamLine.length();
      }

      for (size_t i = 0; i < fileStreamLine.length(); i++) {
        if (fileStreamLine.at(i) == '#') {
          treePositions.push_back({(int)i, currentLine });
        }
      }

      currentLine++;
    }

    int result = countSquares(treePositions, squareLength);
    std::cout << result << std::endl;
  }

  return 0;
}