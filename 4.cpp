#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int getBarcodePattern(const std::string &input) {
  int result = 0;

  int length = (int)input.size();
  for (int i = 1; i <= length; i++) {
    std::string pattern(i, '?');
    bool ok = true;

    for (int j = 0; j < length; j++) {
      char current = input[j];
      if (current == '?') {
        continue;
      }

      int slot = j % i;
      if (pattern[slot] == '?') {
        pattern[slot] = current;
      }

      if (pattern[slot] != current) {
        ok = false;
        break;
      }
    }

    if (ok) {
      result = i;
      break;
    }
  }

  return result;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    return 0;
  }

  std::ifstream fileStream(argv[1]);
  if (fileStream.is_open()) {
    std::vector<std::string> barcodes;

    std::string fileStreamLine;
    while (std::getline(fileStream, fileStreamLine)) {
      barcodes.push_back(fileStreamLine);
    }

    int result = 0;
    for (const std::string &barcode : barcodes) {
      result += getBarcodePattern(barcode);
    }
    std::cout << result << std::endl;
  }

  return 0;
}