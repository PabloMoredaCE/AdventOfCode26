#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <unordered_map>

// Direction order: UP, RIGHT, DOWN, LEFT
const std::unordered_map<char, std::array<bool, 4>> traces = {
  {'|', {true, false, true, false}},
  {'-', {false, true, false, true}},
  {'F', {false, true, true, false}},
  {'7', {false, false, true, true}},
  {'L', {true, true, false, false}},
  {'J', {true, false, false, true}}
};

const std::unordered_map<char, int> times = {
  {'|', 2},
  {'-', 3},
  {'F', 5},
  {'7', 7},
  {'L', 11},
  {'J', 13}
};

const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};

bool is_valid(const std::vector<std::string>& grid, int row, int col, char candidate) {

  int rows = grid.size();
  int cols = grid[0].size();

  for (int d = 0; d < 4; d++) {

    int nr = row + dr[d];
    int nc = col + dc[d];

    bool connects = traces.at(candidate)[d];

    // Check boundaries
    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
      if (connects) { return false; }
      continue;
    }

    char neighbour = grid[nr][nc];

    // Check obstructions
    if (neighbour == '#') {
      if (connects) { return false; }
      continue;
    }

    // Damaged neighbours are still unknown
    if (neighbour == '.') { continue; }

    // Check bidirectional compatibility
    int opposite = (d + 2) % 4;

    if (connects != traces.at(neighbour)[opposite]) {
      return false;
    }
  }

  return true;
}

void repair(std::vector<std::string>& grid) {

  int rows = grid.size();
  int cols = grid[0].size();

  bool changed = true;

  while (changed) {
    changed = false;

    for (int row = 0; row < rows; row++) {
      for (int col = 0; col < cols; col++) {

        // Only process damaged traces
        if (grid[row][col] != '.') { continue; }

        std::vector<char> candidates;

        // Test every possible shape
        for (const auto& entry : traces) {
          char candidate = entry.first;

          if (is_valid(grid, row, col, candidate)) {
            candidates.push_back(candidate);
          }
        }

        // Repair only uniquely determined traces
        if (candidates.size() == 1) {
          grid[row][col] = candidates[0];
          changed = true;
        }
      }
    }
  }
}

long long calculate_time(const std::vector<std::string>& grid) {

  long long total = 0;

  int rows = grid.size();
  int cols = grid[0].size();

  for (int row = 0; row < rows; row++) {
    for (int col = 0; col < cols; col++) {

      char tile = grid[row][col];

      // Ignore damaged traces and obstructions
      if (tile == '.' || tile == '#') { continue; }

      long long factor = 1 + row + 1000LL * col;

      total += times.at(tile) * factor;
    }
  }

  return total;
}

int main() {

  std::ifstream file("board.txt");
  std::vector<std::string> grid;
  std::string line;

  while (std::getline(file, line)) {
    grid.push_back(line);
  }

  if (grid.empty()) {
    std::cerr << "Empty or missing input file\n";
    return 1;
  }

  repair(grid);

  std::cout << calculate_time(grid) << '\n';

  return 0;
}