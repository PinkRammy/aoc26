#include <algorithm>
#include <cctype>
#include <iostream>
#include <fstream>
#include <queue>
#include <regex>
#include <string>
#include <unordered_map>
#include <vector>

enum ButtonType {
  DIGIT,
  MULTIPLY,
  DIVIDE,
  REPLACE,
  OCTAL,
  BACKSPACE
};

struct Button {
  std::string name;
  ButtonType type;
  int value;
  int replace;

  void press(int &value) {
    switch (this->type) {
      case ButtonType::DIGIT:
        if (value == 0) {
            value = this->value;
        }
        else {
            value = value * 10 + this->value;
        }
        break;

      case ButtonType::MULTIPLY:
        value *= this->value;
        break;

      case ButtonType::DIVIDE:
        if (this->value != 0) {
            value /= this->value;
        }
        break;

      case ButtonType::REPLACE: {
        std::string strValue = std::to_string(value);

        std::replace(
            strValue.begin(), strValue.end(),
            this->value + '0',
            this->replace + '0'
        );

        value = std::stoi(strValue);
        break;
      }

      case ButtonType::OCTAL: {
        int dec = value;
        int oct = 0;
        int mul = 1;

        while (dec > 0) {
            oct += (dec % 8) * mul;
            dec /= 8;
            mul *= 10;
        }

        value = oct;
        break;
      }

      case ButtonType::BACKSPACE:
        value /= 10;
        break;

      default:
        break;
    }
  }
};

int main(int argc, char **argv) {
  if (argc != 2) {
    return 0;
  }

  std::ifstream fileStream(argv[1]);
  if (fileStream.is_open()) {
    std::vector<std::string> buttonValues;
    std::regex pattern(R"(\[([^\]]*)\])");

    std::string fileStreamLine;
    while (std::getline(fileStream, fileStreamLine)) {
      if (fileStreamLine.empty()) {
        continue;
      }

      for (auto it = std::sregex_iterator(fileStreamLine.begin(), fileStreamLine.end(), pattern);
        it != std::sregex_iterator();
        it++) {
        buttonValues.push_back((*it)[1].str());
      }
    }

    std::vector<Button> buttons;
    for (const std::string &buttonValue : buttonValues) {
      if (buttonValue.empty()) {
        return -1;
      }

      std::string buttonString = "[" + buttonValue + "]";

      // check if digit
      if (std::all_of(buttonValue.begin(), buttonValue.end(), ::isdigit)) {
        buttons.push_back({ buttonString, ButtonType::DIGIT, std::stoi(buttonValue), 0 });
        continue;
      }

      // check if multiply
      if (buttonValue[0] == '*') {
        std::string multiplyValue = buttonValue;
        multiplyValue.erase(0, 1);
        buttons.push_back({ buttonString, ButtonType::MULTIPLY, std::stoi(multiplyValue), 0 });
        continue;
      }

      // check if divide
      if (buttonValue[0] == '/') {
        std::string divideValue = buttonValue;
        divideValue.erase(0, 1);
        buttons.push_back({ buttonString, ButtonType::DIVIDE, std::stoi(divideValue), 0 });
        continue;
      }

      // check if replace
      size_t replacePos = buttonValue.find("->");
      if (replacePos != std::string::npos) {
        std::string replaceValueA = buttonValue.substr(0, replacePos);
        std::string replaceValueB = buttonValue.substr(replacePos + 2);
        buttons.push_back({ buttonString, ButtonType::REPLACE, std::stoi(replaceValueA), std::stoi(replaceValueB) });
        continue;
      }

      // check if octal
      if (buttonValue == "oct") {
        buttons.push_back({ buttonString, ButtonType::OCTAL, 0, 0 });
        continue;
      }

      // check if backspace
      if (buttonValue == "bksp") {
        buttons.push_back({ buttonString, ButtonType::BACKSPACE, 0, 0 });
        continue;
      }
    }

    std::unordered_map<int, std::vector<Button>> result;
    std::queue<std::pair<int, int>> queue;

    queue.push({ 0, 0 });
    result[0] = {};

    while(!queue.empty()) {
      std::pair<int, int> current = queue.front();
      queue.pop();

      if (current.second == 3) {
        continue;
      }

      for(auto button : buttons) {
        int next = current.first;
        button.press(next);

        if (result.find(next) == result.end()) {
          std::vector<Button> path = result[current.first];
          path.push_back(button);

          result[next] = path;
          queue.push({ next, current.second + 1 });
        }
      }
    }

    int sum = 0;
    for (auto kv : result) {
      sum += kv.first;
    }
    std::cout << sum << std::endl;
  }

  return 0;
}