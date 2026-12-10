#include <vector>
#include <string>
#include <queue>
#include <fstream>
#include <iostream>


int bfs(const std::vector<std::string>& grid, int start_row, int start_col) {

  int rows = grid.size();
  int cols = grid[0].size();
  // Distance matrix
  std::vector<std::vector<int>> dist(rows, std::vector<int>(cols, -1));

  std::queue<std::pair<int, int>> pending;
    
  const int dr[] = {-1, 0, 1, 0};
  const int dc[] = {0, 1, 0, -1};

  pending.push({start_row, start_col});
  dist[start_row][start_col] = 0;

  // Explore neighbouring tiles
  while (!pending.empty()) {
    auto current = pending.front();
    pending.pop();

    int row = current.first;
    int col = current.second;

    // Check whether we have reached a shelter
    if (grid[row][col] == 'S') {
      return dist[row][col];
    }

    for (int d = 0; d < 4; d++) {

      int nr = row + dr[d];
      int nc = col + dc[d];

      // Checks
      if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) { continue; }

      if(grid[nr][nc] == '#') { continue; }

      if(dist[nr][nc] != -1) { continue; }

      // Update distance
      dist[nr][nc] = dist[row][col] + 1;
      // Add to queue
      pending.push({nr, nc});

    }
  }

  return -1;
}

int main() {

  std::vector<std::vector<std::string>> regions;
  std::vector<std::string> grid;

  std::ifstream file("grids.txt");
  std::string line;
  while (std::getline(file, line)) {
    if(line.empty()) {
      if(!grid.empty()) { regions.push_back(grid); }
      grid.clear();
      continue;
    }
    grid.push_back(line);
  }

  // Last nonempty grid
  if(!grid.empty()) { regions.push_back(grid); }

  long result = 1;

  for(std::size_t i = 0; i < regions.size(); i++) {
    std::vector<std::pair<int, int>> robots;

    for(std::size_t j = 0; j < regions[i].size(); j++) {
      for(std::size_t k = 0; k < regions[i][j].size(); k++) {
        if(regions[i][j][k] == '@') {
          robots.push_back({j, k});
        }
      }
    }
    
    long instructions = 0;
    for (const auto& robot : robots) {
      long aux = 0;
      aux = bfs(regions[i], robot.first, robot.second);
      if (aux == -1) {
        std::cerr << "Unreachable shelter in region " << i + 1
          << " for robot at (" << robot.first
          << ", " << robot.second << ")\n";
        return 1;
      }
      instructions += aux;
    }

    result *= instructions;
  }

  std::cout << result << std::endl;
  return 0;
}