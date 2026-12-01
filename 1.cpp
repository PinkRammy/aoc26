#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <string>

int main(int argc, char **argv) {
  if (argc != 2) {
    return 0;
  }

  std::ifstream fileStream(argv[1]);
  if (fileStream.is_open()) {
    std::map<std::string, int> ids;

    std::string fileStreamLine;
    while (std::getline(fileStream, fileStreamLine)) {
      ids[fileStreamLine]++;
    }

    std::multimap<int, std::string, std::greater<>> sortedIds;
    std::transform(
      ids.begin(), ids.end(),
      std::inserter(sortedIds, sortedIds.end()),
      [](const auto &pair) {
        return std::make_pair(pair.second, pair.first);
      }
    );

    int result = 1;
    int count = 0;
    for (auto id = sortedIds.begin(); id != sortedIds.end(); ++id) {
      if (count == 3) {
        break;
      }

      result *= std::stoi(id->second);
      count++;
    }

    std::cout << result << std::endl;
  }

  return 0;
}