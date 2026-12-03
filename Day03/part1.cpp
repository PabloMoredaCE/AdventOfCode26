#include <vector>
#include <string>
#include <fstream>
#include <iostream>


int main() {

  std::vector<std::string> grid;
  std::ifstream file("squares.txt");
  std::string line;

  while (std::getline(file, line)) {
    grid.push_back(line);
  }

  int total = 0;

  int rows = grid.size();
  int cols = grid[0].size();
  for (int row = 0; row < rows; row++) {
    for (int col = 0; col < cols; col++) {
      // Check if the starting position contains a tree
      if(grid[row][col] == '#') {
        // Loop through all possible square sizes
        for(int size = 1; row + size < rows && col + size < cols; size++) {
          // Check the remaining three corners
          if(grid[row][col + size] == '#' && grid[row + size][col] == '#' && grid[row + size][col + size] == '#') {
            // Increment the total if a square exists
            total++;
          }
        }
      }
    }
  }

  std::cout << total << '\n';
  return 0;
}