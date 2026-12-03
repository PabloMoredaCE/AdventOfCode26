#include <vector>
#include <string>
#include <fstream>
#include <iostream>

bool is_inside(const std::pair<int, int>& p, int rows, int cols) {
    return p.first >= 0 && p.first < rows && p.second >= 0 && p.second < cols;
}

int main() {

  std::vector<std::string> grid;
  std::ifstream file("squares.txt");
  std::string line;

  while (std::getline(file, line)) {
    grid.push_back(line);
  }

  int total = 0;

  std::vector<std::pair<int,int>> trees;

  int rows = grid.size();
  int cols = grid[0].size();
  for (int row = 0; row < rows; row++) {
    for (int col = 0; col < cols; col++) {
      // Check if the starting position contains a tree
      if(grid[row][col] == '#') {
        // Store the tree
        trees.push_back({row, col});
      }
    }
  }

  for (const auto& a : trees) {
    for (const auto& b : trees) {
      if(a == b) { continue; }
      
      // Using a rotation matrix
      // Calculate dr and dc
      int dr = b.first - a.first;
      int dc = b.second - a.second;

      // Calculate the other two corners
      std::pair<int, int> corner3 = {a.first + dc, a.second - dr};
      std::pair<int, int> corner4 = {b.first + dc, b.second - dr};

      // Check boundaries
      if(!is_inside(corner3, rows, cols) || !is_inside(corner4, rows, cols)) {
        continue;
      }
      
      // Check if the other corners contain trees
      if(grid[corner3.first][corner3.second] == '#' &&  grid[corner4.first][corner4.second] == '#') {
        // Increment total
        total++;
      }
    }
  }

  // Avoidance of duplicates
  total /= 4;

  std::cout << total << '\n';
  return 0;
}