#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_set>
#include <algorithm>

// Function to convert decimal to octal
long long decimalToOctal(long long n) {
  if (n == 0) { return 0; }

  int octalNum[100];
  int i = 0;
  while (n > 0) {
    // Store the remainder as an octal digit
    octalNum[i++] = n % 8;

    // Reduce the number
    n /= 8;
  }

  long long result = 0;
  for (int j = i - 1; j >= 0; j--) {
    result = result * 10 + octalNum[j];
  }

  return result;
}

long long apply_button(long long number, const std::string& button) {

  // Identify the operation
  std::string operation = button.substr(1, button.size() - 2);
  if (operation == "oct") {
    // Convert to octal
    return decimalToOctal(number);
  } else if (operation == "bksp") {
    return number / 10;
  }
  else if (operation[0] == '*') {
    return number * std::stoll(operation.substr(1));
  }
  else if (operation[0] == '/') {
    return number / std::stoll(operation.substr(1));
  } else if (operation.find("->") != std::string::npos) {
    // Replace digits
    std::string value = std::to_string(number);
    std::replace(value.begin(), value.end(), operation[0], operation[3]);
    return std::stoll(value);
  } else {
    // Append number
    return std::stoll(std::to_string(number) + operation);
  }

  // Return the new displayed number
}

int main() {
  std::ifstream file("buttons.txt");
  std::vector<std::string> buttons;
  std::string button;

  while (file >> button) {
    buttons.push_back(button);
  }

  std::unordered_set<long long> visited;
  std::queue<std::pair<long long, int>> q;
  
  visited.insert(0);
  q.push({0,0});

  while(!q.empty()) {
    long long number = q.front().first;
    int depth = q.front().second;
    q.pop();

    if (depth == 3) { continue; }

    for (const auto& button : buttons) {

      long long next = apply_button(number, button);

      if(visited.find(next) == visited.end()) {
        // Insert it into visited
        visited.insert(next);
        // Push it into the queue with the updated depth
        q.push({next, depth + 1});
      }
    }
  }
  long long total = 0;

  for (const auto& number : visited) { total += number; }

  std::cout << total << '\n';
  return 0;
}