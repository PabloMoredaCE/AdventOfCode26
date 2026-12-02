#include <fstream>
#include <iostream>
#include <unordered_map>
#include <string>
#include <utility>

int main() {

  std::ifstream path("numbers.txt");
    // Map the existing numbers
    std::unordered_map<int, int> m;
    std::string line;

    // Create common numbers as pairs
    std::pair<int, int> first = {0, 0};
    std::pair<int, int> second = {0, 0};
    std::pair<int, int> third = {0, 0};

    // Get all numbers from file
    while(std::getline(path, line)) {
      int num = stoi(line);
      // For each, if it exists, adds 1 to its value
      // If it doesn't, it adds the key and 1 to its value
      m[num]++;
    }

    // Go through all numbers
    for(const auto& x : m){
      if (x.second > first.second) {
        third = second;
        second = first;
        first = x;
      }
      else if (x.second > second.second) {
          third = second;
          second = x;
      }
      else if (x.second > third.second) {
          third = x;
      }
    }

    long long result = first.first * second.first * third.first;
    std::cout << result << '\n';
    return 0;
}