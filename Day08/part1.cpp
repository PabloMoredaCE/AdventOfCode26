#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>

int main() {
  std::ifstream file("password.txt");
  std::string line;
  std::string seed;

  int start = 0;
  int length = 0;

  // Seed
  std::getline(file, line);
  std::size_t pos = line.find(':');
  seed = line.substr(pos + 2);

  // Start
  std::getline(file, line);
  pos = line.find(':');
  start = std::stoi(line.substr(pos + 2));

  // Length
  std::getline(file, line);
  pos = line.find(':');
  length = std::stoi(line.substr(pos + 2));

  int n = 1;

  while (seed.size() < start + length - 1) {
    // Extract n characters starting at index n - 1
    std::string aux = seed.substr(n - 1, n);
    // Reverse the extracted substring
    std::reverse(aux.begin(), aux.end());
    // Append it to seed
    seed += aux;
  
    n++;
  }

  std::string password = seed.substr(start - 1, length);
  std::cout << password << std::endl;
}