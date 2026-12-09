#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <unordered_map>
#include <stack>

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

// Check whether coordinates are inside the grid
bool inside(int row, int col, int rows, int cols) {
  return row >= 0 && row < rows &&
         col >= 0 && col < cols;
}

// Check whether a candidate satisfies local constraints
bool is_valid(const std::vector<std::string>& grid,
              int row, int col, char candidate) {

  int rows = grid.size();
  int cols = grid[0].size();

  for (int d = 0; d < 4; d++) {

    int nr = row + dr[d];
    int nc = col + dc[d];

    bool connects = traces.at(candidate)[d];

    // Check boundaries
    if (!inside(nr, nc, rows, cols)) {
      if (connects) { return false; }
      continue;
    }

    char neighbour = grid[nr][nc];

    // Check obstructions
    if (neighbour == '#') {
      if (connects) { return false; }
      continue;
    }

    // Unknown neighbour
    if (neighbour == '.') { continue; }

    int opposite = (d + 2) % 4;

    // Connections must be bidirectional
    if (connects != traces.at(neighbour)[opposite]) {
      return false;
    }
  }

  return true;
}

// Find every valid candidate for a damaged tile
std::vector<char> get_candidates(
    const std::vector<std::string>& grid,
    int row, int col) {

  std::vector<char> candidates;

  for (const auto& entry : traces) {
    if (is_valid(grid, row, col, entry.first)) {
      candidates.push_back(entry.first);
    }
  }

  return candidates;
}

// Constraint propagation
bool repair(std::vector<std::string>& grid) {

  int rows = grid.size();
  int cols = grid[0].size();

  bool changed = true;

  while (changed) {
    changed = false;

    for (int row = 0; row < rows; row++) {
      for (int col = 0; col < cols; col++) {

        if (grid[row][col] == '#') { continue; }

        // Validate existing traces
        if (grid[row][col] != '.') {
          if (!is_valid(grid, row, col, grid[row][col])) {
            return false;
          }
          continue;
        }

        auto candidates = get_candidates(grid, row, col);

        // Contradiction
        if (candidates.empty()) {
          return false;
        }

        // Only one possible shape
        if (candidates.size() == 1) {
          grid[row][col] = candidates[0];
          changed = true;
        }
      }
    }
  }

  return true;
}

// Count all non-obstruction tiles
int count_tiles(const std::vector<std::string>& grid) {

  int total = 0;

  for (const auto& line : grid) {
    for (char tile : line) {
      if (tile != '#') {
        total++;
      }
    }
  }

  return total;
}

// Detect premature closed circuits using DFS
bool has_premature_cycle(
    const std::vector<std::string>& grid,
    int total_tiles) {

  int rows = grid.size();
  int cols = grid[0].size();

  std::vector<std::vector<bool>> visited(
      rows, std::vector<bool>(cols, false));

  for (int row = 0; row < rows; row++) {
    for (int col = 0; col < cols; col++) {

      char tile = grid[row][col];

      if (tile == '#' || tile == '.' ||
          visited[row][col]) {
        continue;
      }

      std::stack<std::pair<int, int>> pending;

      pending.push({row, col});
      visited[row][col] = true;

      int component_size = 0;
      bool closed = true;

      while (!pending.empty()) {

        auto current = pending.top();
        pending.pop();

        int r = current.first;
        int c = current.second;

        component_size++;

        char current_tile = grid[r][c];

        // Follow the trace connections
        for (int d = 0; d < 4; d++) {

          if (!traces.at(current_tile)[d]) {
            continue;
          }

          int nr = r + dr[d];
          int nc = c + dc[d];

          if (!inside(nr, nc, rows, cols)) {
            return true;
          }

          char neighbour = grid[nr][nc];

          // The component is still open
          if (neighbour == '.') {
            closed = false;
            continue;
          }

          if (neighbour == '#') {
            return true;
          }

          int opposite = (d + 2) % 4;

          if (!traces.at(neighbour)[opposite]) {
            return true;
          }

          if (!visited[nr][nc]) {
            visited[nr][nc] = true;
            pending.push({nr, nc});
          }
        }
      }

      // A closed circuit must contain every tile
      if (closed && component_size < total_tiles) {
        return true;
      }
    }
  }

  return false;
}

// Recursive backtracking solver
bool solve(std::vector<std::string>& grid,
           int total_tiles) {

  // Apply constraint propagation
  if (!repair(grid)) {
    return false;
  }

  // Reject premature closed loops
  if (has_premature_cycle(grid, total_tiles)) {
    return false;
  }

  int rows = grid.size();
  int cols = grid[0].size();

  int best_row = -1;
  int best_col = -1;

  std::vector<char> best_candidates;

  // Minimum Remaining Values heuristic
  for (int row = 0; row < rows; row++) {
    for (int col = 0; col < cols; col++) {

      if (grid[row][col] != '.') {
        continue;
      }

      auto candidates = get_candidates(grid, row, col);

      if (candidates.empty()) {
        return false;
      }

      if (best_row == -1 ||
          candidates.size() < best_candidates.size()) {

        best_row = row;
        best_col = col;
        best_candidates = candidates;
      }
    }
  }

  // No damaged tiles remain.
  // Local constraints and cycle detection already passed.
  if (best_row == -1) {
    return true;
  }

  // Explore every possible candidate
  for (char candidate : best_candidates) {

    // Preserve the original state
    std::vector<std::string> next_grid = grid;

    next_grid[best_row][best_col] = candidate;

    // Recursively try the new configuration
    if (solve(next_grid, total_tiles)) {
      grid = std::move(next_grid);
      return true;
    }
  }

  // Every candidate failed
  return false;
}

// Calculate the total printing time
long long calculate_time(
    const std::vector<std::string>& grid) {

  long long total = 0;

  int rows = grid.size();
  int cols = grid[0].size();

  for (int row = 0; row < rows; row++) {
    for (int col = 0; col < cols; col++) {

      char tile = grid[row][col];

      if (tile == '#' || tile == '.') {
        continue;
      }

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
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }

    if (!line.empty()) {
      grid.push_back(line);
    }
  }

  if (grid.empty()) {
    std::cerr << "Empty or missing input file\n";
    return 1;
  }

  int total_tiles = count_tiles(grid);

  if (solve(grid, total_tiles)) {
    std::cout << calculate_time(grid) << '\n';
  } else {
    std::cerr << "No valid circuit found\n";
    return 1;
  }

  return 0;
}