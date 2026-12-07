#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <unordered_map>

std::pair<int, int> solve(const std::string& name, const std::unordered_map<std::string, std::string>& instructions, 
  std::unordered_map<std::string, std::pair<int, int>>& coords) {

  // Check if the coordinates are already known
  if (coords.find(name) != coords.end()) {
    return coords.at(name);
  }  

  // Retrieve the instruction
  std::string instruction;
  instruction = instructions.at(name);

    // Case 1: Absolute coordinates
    if(instruction.find("at ") == 0) {
      std::string position = instruction.substr(3);
      
      int comma = position.find(',');

      int x = std::stoi(position.substr(0, comma));
      int y = std::stoi(position.substr(comma + 1));

      coords[name] = {x, y};
    } else if(instruction.find("between ") == 0) {
      // Case 2: Midpoint
      std::string position = instruction.substr(8);
      int pos = position.find(" and ");

      std::string name1 = position.substr(0, pos);
      std::string name2 = position.substr(pos + 5);
      // Using recursive calls
      std::pair<int, int> first = solve(name1, instructions, coords);
      std::pair<int, int> second = solve(name2, instructions, coords);

      int x = (first.first + second.first) / 2;
      int y = (first.second + second.second) / 2;
      coords[name] = {x, y};
 
    } else {
      // Case 3: Relative coordinates
      int pos = instruction.find( " from ");
      
      std::string position = instruction.substr(0, pos);
      std::string ref = instruction.substr(pos + 6);

      int comma = position.find(',');

      int dx = std::stoi(position.substr(0, comma));
      int dy = std::stoi(position.substr(comma + 1));
      // Recursively resolve both reference locations
      std::pair<int, int> base = solve(ref, instructions, coords);

      int x = base.first + dx;
      int y = base.second + dy;
      coords[name] = {x, y};
    }

    // Store and return the calculated coordinates
    return coords.at(name);
}

int main() {


  std::unordered_map<std::string, std::string> instructions;
  std::unordered_map<std::string, std::pair<int, int>> coords;

  std::ifstream file("coords.txt");
  std::string line;
  while (std::getline(file, line)) {
    std::size_t pos = line.find(" is ");

    std::string name = line.substr(0, pos);
    std::string instruction = line.substr(pos + 4);

    instructions[name] = instruction;
  }

  auto result = solve("SHOVEL", instructions, coords);

  std::cout << result.first << "," << result.second << '\n';
  return 0;
}