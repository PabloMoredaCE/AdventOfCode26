#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_set>
#include <algorithm>
#include <unordered_map>
#include <sstream>


int main() {
  std::ifstream file("lights.txt");
  std::unordered_map<int, std::vector<int>> graph;
  std::string line;

  while (std::getline(file, line)) {
    int pos = line.find('-');

    int id = std::stoi(line.substr(0, pos));

    std::string neighbours = line.substr(pos + 1);

    std::stringstream ss(neighbours);
    std::string token;

    while (std::getline(ss, token, ',')) {
      int neighbour = std::stoi(token);

      // Insert both directions into graph
      graph[id].push_back(neighbour);
      graph[neighbour].push_back(id);
    }
  }

  std::unordered_set<int> visited;
  std::queue<int> q;
  
  for (const auto& x : graph) {
    if (x.second.size() < 4) {
      visited.insert(x.first);
      q.push(x.first);
    }
  }

  int center = 0;

  while(!q.empty()) {
    int current = q.front();
    q.pop();

    center = current;
    for (const auto& next : graph[current]) {
      if (visited.find(next) == visited.end()) {
        visited.insert(next);
        q.push(next);
      }
    }
  }

  std::cout << center << std::endl;
  return 0;
}