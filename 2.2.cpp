#include <algorithm>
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

std::unordered_map<char, int> distances = {
  { 'r', 6 },
  { 'o', 1 },
  { 'y', 2 },
  { 'g', 3 },
  { 'b', 4 },
  { 'v', 5 }
};

const std::string BEST_ROUTE = "rvbgyo";

int totalDistance(const std::string &route) {
  int sum = 0;
  int lastPosition = positions[ROYGBV[0]];

  for (char c : route) {
    int currentPosition = positions[c];
    int distance = (currentPosition - lastPosition + ROYGBV.length()) % ROYGBV.length();
    if (distance == 0) {
      distance = ROYGBV.length();
    }

    sum += distance;
    lastPosition = currentPosition;
  }

  return sum;
}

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

    std::unordered_map<char, int> counts;
    for (size_t i = 0; i < route.length(); ++i) {
      counts[route[i]]++;
    }

    std::string routeChars;
    for (auto &pair : counts) {
      routeChars += pair.first;
    }

    std::sort(routeChars.begin(), routeChars.end(), [](char a, char b) {
      return distances[a] > distances[b];
    });

    std::string longestRoute;
    for (char c : routeChars) {
      longestRoute += std::string(counts[c], c);
    }

    std::cout << totalDistance(longestRoute) << std::endl;
  }

  return 0;
}