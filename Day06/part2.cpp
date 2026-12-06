#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <sstream>
#include <cmath>
#include <utility>

// BFS to calculate distances from a starting vertex
std::unordered_map<int, int> bfs(const std::unordered_map<int, std::vector<int>>& graph, int start) {
  std::unordered_set<int> visited;
  std::unordered_map<int, int> distances;
  std::queue<std::pair<int, int>> q;

  visited.insert(start);
  q.push({start, 0});

  while (!q.empty()) {
    int current = q.front().first;
    int depth = q.front().second;
    q.pop();

    distances[current] = depth;

    for (const auto& next : graph.at(current)) {
      if (visited.find(next) == visited.end()) {
        visited.insert(next);
        q.push({next, depth + 1});
      }
    }
  }

  return distances;
}

int main() {
  std::ifstream file("lights.txt");
  std::unordered_map<int, std::vector<int>> graph;
  std::string line;

  // Read the graph
  while (std::getline(file, line)) {
    int pos = line.find('-');
    int id = std::stoi(line.substr(0, pos));

    std::string neighbours = line.substr(pos + 1);
    std::stringstream ss(neighbours);
    std::string token;

    while (std::getline(ss, token, ',')) {
      int neighbour = std::stoi(token);

      // Insert both directions
      graph[id].push_back(neighbour);
      graph[neighbour].push_back(id);
      }
  }

  // Calculate grid side length
int size = std::sqrt(graph.size());

// Find the four corners
std::vector<int> corners;

for (const auto& x : graph) {
    std::unordered_set<int> neighbours(
        x.second.begin(), x.second.end());

    if (neighbours.size() == 2) {
        corners.push_back(x.first);
    }
}

// Select the first corner
int cornerA = corners[0];

// Calculate distances from corner A
auto distA = bfs(graph, cornerA);

// Find an adjacent corner
int cornerB = -1;

for (int corner : corners) {
    if (distA.at(corner) == size - 1) {
        cornerB = corner;
        break;
    }
}

// Calculate distances from corner B
auto distB = bfs(graph, cornerB);

// Reconstruct relative coordinates
std::unordered_map<int, std::pair<int, int>> coords;

for (const auto& vertex : graph) {
    int id = vertex.first;

    int x = (distA.at(id) - distB.at(id) + size - 1) / 2;
    int y = distA.at(id) - x;

    coords[id] = {x, y};
}

// Try all possible rotations and reflections
for (int swap = 0; swap < 2; swap++) {
  for (int sx : {-1, 1}) {
    for (int sy : {-1, 1}) {
      // Transform relative coordinates
      auto transform = [&](int id) {
        auto p = coords.at(id);

        int x = swap ? p.second : p.first;
        int y = swap ? p.first : p.second;

        return std::pair<int, int>{sx * x, sy * y};
      };

      auto p1 = transform(1);
      auto p2 = transform(2);
      auto p3 = transform(3);

      // Translate light 1 to its known position
      int dx = 47 - p1.first;
      int dy = 30 - p1.second;

      // Check the other reference lights
      if (p2.first + dx == 29 && p2.second + dy == 59 && p3.first + dx == 56 && p3.second + dy == 35) {
        auto target = transform(2026);

        std::cout << target.first + dx << "," << target.second + dy << '\n';

        return 0;
      }
    }
  }
}

std::cerr << "No valid orientation found\n";
return 1;
}