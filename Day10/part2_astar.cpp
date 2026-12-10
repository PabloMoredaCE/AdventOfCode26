#include <vector>
#include <string>
#include <queue>
#include <set>
#include <fstream>
#include <iostream>


#include <astar/astar.h>
#include <functional>
#include <algorithm>
#include <limits>
#include <utility>
#include <cstddef>
#include <cstdlib>

using State = std::vector<std::pair<int, int>>;
using DistanceMap = std::vector<std::vector<int>>;

struct RobotStateHash {
  std::size_t operator()(const State& robots) const noexcept {
    std::size_t seed = robots.size();

    for (const auto& [row, col] : robots) {
      seed ^= std::hash<int>{}(row)
        + 0x9e3779b9 + (seed << 6) + (seed >> 2);

      seed ^= std::hash<int>{}(col)
        + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }

    return seed;
  }
};


bool is_goal(const std::vector<std::string>& grid, const std::vector<std::pair<int, int>>& robots) {
  for (const auto& robot : robots) {
    if (grid[robot.first][robot.second] != 'S') {
      return false;
    }
  }

  return true;
}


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

std::vector<astar::Transition<State>> successors(const std::vector<std::string>& grid, const State& robots) {

  std::vector<astar::Transition<State>> transitions;

  for (int d = 0; d < 4; ++d) {
    State next = move_robots(grid, robots, d);

    transitions.push_back({.state = std::move(next), .cost = 1});
  }

  return transitions;
}

int manhattan_heuristic(const State& robots, const State& shelters) {

  int maximum = 0;
  for (const auto& robot : robots) {
    int minimum = std::numeric_limits<int>::max();
    for (const auto& shelter : shelters) {
      int distance = std::abs(robot.first - shelter.first) + std::abs(robot.second - shelter.second);
      minimum = std::min(minimum, distance);
    }

    maximum = std::max(maximum, minimum);
  }

  return maximum;
}

DistanceMap build_distance_map(const std::vector<std::string>& grid) {

  int rows = grid.size();
  int cols = grid[0].size();

  DistanceMap distances(rows, std::vector<int>(cols, -1));

  std::queue<std::pair<int, int>> pending;

  // Multi-source BFS initialization
  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < cols; ++c) {
      if (grid[r][c] == 'S') {
        distances[r][c] = 0;
        pending.emplace(r, c);
      }
    }
  }

  const int dr[] = {-1, 0, 1, 0};
  const int dc[] = {0, 1, 0, -1};

  while (!pending.empty()) {
    auto [row, col] = pending.front();
    pending.pop();

    for (int d = 0; d < 4; ++d) {
      int nr = row + dr[d];
      int nc = col + dc[d];

      if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) { continue; }

      if (grid[nr][nc] == '#') { continue; }
      if (distances[nr][nc] != -1) { continue; }

      distances[nr][nc] = distances[row][col] + 1;
      pending.emplace(nr, nc);
    }
  }

  return distances;
}


int shortest_path_heuristic(const State& robots, const DistanceMap& distances) {
  int maximum = 0;

  for (const auto& [row, col] : robots) {
    maximum = std::max(maximum, distances[row][col]);
  }

  return maximum;
}

astar::SearchResult<State> solve_astar(const std::vector<std::string>& grid, const State& robots) {

  //State shelters;
  DistanceMap distances = build_distance_map(grid);

  for (const auto& [row, col] : robots) {
    if (distances[row][col] == -1) { return {}; }
  }

  astar::AStar<State, RobotStateHash> search;

  return search.run(robots,
    [&](const State& state) {return successors(grid, state);},
    [&](const State& state) {return shortest_path_heuristic(state, distances);},
    [&](const State& state) {return is_goal(grid, state);}
  );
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

  long long result = 1;

  for(std::size_t i = 0; i < regions.size(); i++) {
    std::vector<std::pair<int, int>> robots;

    for(std::size_t j = 0; j < regions[i].size(); j++) {
      for(std::size_t k = 0; k < regions[i][j].size(); k++) {
        if(regions[i][j][k] == '@') {
          robots.push_back({static_cast<int>(j), static_cast<int>(k)});;
        }
      }
    }
    
    auto solution = solve_astar(regions[i], robots);

    int instructions = solution.found ? solution.total_cost : -1;
    std::cout << "\nRegion " << i + 1 << '\n';
    std::cout << "Instructions: " << instructions << '\n';
    std::cout << "Expanded states: " << solution.stats.expanded_nodes << '\n';
    std::cout << "Generated states: " << solution.stats.generated_nodes << '\n';
    std::cout << "Peak open size: " << solution.stats.peak_open_size << '\n';
    std::cout << "Execution time: " << solution.stats.execution_time_ms << " ms\n";

    result *= instructions;
  }

  std::cout << result << std::endl;
  return 0;
}