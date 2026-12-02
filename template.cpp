#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char **argv) {
  if (argc != 2) {
    return 0;
  }

  std::ifstream fileStream(argv[1]);
  if (fileStream.is_open()) {
    std::string fileStreamLine;
    while (std::getline(fileStream, fileStreamLine)) {
      
    }
  }

  return 0;
}