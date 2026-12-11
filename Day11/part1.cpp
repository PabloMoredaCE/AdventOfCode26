#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

int main() {

  std::ifstream file("registers.txt");
  std::string line;
  long long acc = 2026;

  while (std::getline(file, line)) {
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string token;

    while (iss >> token) {
      tokens.push_back(token);
    }

    
    if (tokens[3] == "+") {
      if(tokens.size() == 5) {
        acc += std::stoll(tokens[4]);
      } else if(tokens.size() == 9) {
         if (tokens[7] == "<") {
            if (acc < std::stoll(tokens[8])) { acc += std::stoll(tokens[4]); }
          } else if (tokens[7] == ">") {
            if (acc > std::stoll(tokens[8])) { acc += std::stoll(tokens[4]); }
        }
      }
      
    } else {
      if(tokens.size() == 5) {
        acc = std::stoll(tokens[2]) - acc;
      } else if(tokens.size() == 9) {
         if (tokens[7] == "<") {
            if (acc < std::stoll(tokens[8])) { acc = std::stoll(tokens[2]) - acc; }
          } else if (tokens[7] == ">") {
            if (acc > std::stoll(tokens[8])) { acc = std::stoll(tokens[2]) - acc; }
        }
      }
    }
  }

  std::cout << acc << std::endl;
  return 0;
}