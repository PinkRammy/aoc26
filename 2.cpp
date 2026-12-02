#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

const std::string ROYGBV = "roygbv";
std::unordered_map<char, int> positions = {
  { 'r', 1 },
  { 'o', 2 },
  { 'y', 3 },
  { 'g', 4 },
  { 'b', 5 },
  { 'v', 6 }
};

int main(int argc, char **argv) {
  if (argc != 2) {
    return 0;
  }

  std::ifstream fileStream(argv[1]);
  if (fileStream.is_open()) {
    std::string route;
    std::string fileStreamLine;
    while (std::getline(fileStream, fileStreamLine)) {
      if (fileStreamLine.at(0) == '#') {
        continue;
      }
      route = fileStreamLine;
    }

    int sum = 0;
    int lastPosition = positions['r'];

    for (char &c : route) {
      int currentPosition = positions[c];
      int distance = (currentPosition - lastPosition + ROYGBV.length()) % ROYGBV.length();
      if (distance == 0) {
        distance = ROYGBV.length();
      }

      sum += distance;
      lastPosition = currentPosition;
    }

    std::cout << sum << std::endl;
  }

  return 0;
}