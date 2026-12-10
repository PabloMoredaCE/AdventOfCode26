#include <vector>
#include <string>
#include <queue>
#include <set>
#include <fstream>
#include <iostream>


bool is_goal(const std::vector<std::string>& grid, const std::vector<std::pair<int, int>>& robots) {
  for (const auto& robot : robots) {
    if (grid[robot.first][robot.second] != 'S') {
      return false;
    }
  }

  return true;
}

using State = std::vector<std::pair<int, int>>;

State move_robots(const std::vector<std::string>& grid, const State& robots, int direction) {

  const int dr[] = {-1, 0, 1, 0};
  const int dc[] = {0, 1, 0, -1};

  State next = robots;
  int rows = grid.size();
  int cols = grid[0].size();

  for (std::size_t i = 0; i < robots.size(); i++) {
    int row = robots[i].first;
    int col = robots[i].second;

    int nr = row + dr[direction];
    int nc = col + dc[direction];

    // Checks
    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) { continue; }

    if(grid[nr][nc] == '#') { continue; }

    next[i] = {nr, nc};
  }

  return next;
}

int bfs(const std::vector<std::string>& grid, const State& robots) {

  std::set<State> visited;
  std::queue<std::pair<State, int>> pending;

  pending.push({robots, 0});
  visited.insert(robots);
    
  while (!pending.empty()) {
    auto current = pending.front();
    pending.pop();

    State positions = current.first;
    int distance = current.second;

    if (is_goal(grid, positions)) {
      return distance;
    }

    for (int d = 0; d < 4; d++) {

      State next = move_robots(grid, positions, d);

      if (visited.find(next) != visited.end()) { continue; }

      visited.insert(next);

      // Add next to the queue with distance + 1
      pending.emplace(next, distance + 1);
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
          robots.push_back({static_cast<int>(j), static_cast<int>(k)});;
        }
      }
    }
    
    int instructions = bfs(regions[i], robots);

    if (instructions == -1) {
      std::cerr << "Unable to solve region " << i + 1 << '\n';
      return 1;
    }

    result *= instructions;
  }

  std::cout << result << std::endl;
  return 0;
}