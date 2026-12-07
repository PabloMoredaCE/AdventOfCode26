#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <unordered_map>
#include <cmath>
#include <algorithm>
#include <stdexcept>

const long double EPS = 1e-12L;

// Assign a matrix column to each location
int get_id(const std::string& name, std::unordered_map<std::string, int>& ids) {
  if (ids.find(name) == ids.end()) {
    int id = ids.size();
    ids[name] = id;
  }

  return ids.at(name);
}

// Convert a coordinate string into a pair
std::pair<long double, long double> parse_coords(const std::string& position) {

  int comma = position.find(',');

  long double x = std::stold(position.substr(0, comma));
  long double y = std::stold(position.substr(comma + 1));

  return {x, y};
}

// Gauss-Jordan elimination
std::vector<int> gaussian(std::vector<std::vector<long double>>& matrix, int n) {

  int rows = matrix.size();
  int row = 0;

  // Store the pivot row of each variable
  std::vector<int> pivot(n, -1);

  for (int col = 0; col < n && row < rows; col++) {
    // Find the best pivot
    int selected = row;
    for (int i = row + 1; i < rows; i++) {
      if (std::abs(matrix[i][col]) > std::abs(matrix[selected][col])) { selected = i; }
    }

    // No pivot: free variable
    if (std::abs(matrix[selected][col]) < EPS) { continue; }

    std::swap(matrix[selected], matrix[row]);

    // Normalize the pivot row
    long double divisor = matrix[row][col];

    for (int j = col; j < n + 2; j++) { matrix[row][j] /= divisor; }

    // Eliminate this variable from other rows
    for (int i = 0; i < rows; i++) {
      if (i == row) { continue; }

      long double factor = matrix[i][col];
      if (std::abs(factor) < EPS) { continue; }

      for (int j = col; j < n + 2; j++) { matrix[i][j] -= factor * matrix[row][j]; }
    }

    pivot[col] = row;
    row++;
  }

  return pivot;
}

int main() {
  std::ifstream file("coords.txt");
  std::unordered_map<std::string, int> ids;
  std::vector<std::pair<std::string, std::string>> instructions;
  std::string line;

  // Read all instructions
  while (std::getline(file, line)) {
    if (line.empty()) { continue; }
    if (line.back() == '\r') { line.pop_back(); }

    int pos = line.find(" is ");

    std::string name = line.substr(0, pos);
    std::string instruction = line.substr(pos + 4);

    instructions.push_back({name, instruction});
    get_id(name, ids);

    // Register referenced locations too
    if (instruction.find("between ") == 0) {
      std::string position = instruction.substr(8);
      int pos = position.find(" and ");
      get_id(position.substr(0, pos), ids);
      get_id(position.substr(pos + 5), ids);

    } else if (instruction.find("at ") != 0) {
      int pos = instruction.find(" from ");
      get_id(instruction.substr(pos + 6), ids);
    }
  }

  int n = ids.size();
  int m = instructions.size();

  // n variables + two coordinate columns
  std::vector<std::vector<long double>> matrix(m, std::vector<long double>(n + 2, 0));

  // Build the equations
  for (int i = 0; i < m; i++) {
    const std::string& name = instructions[i].first;
    const std::string& instruction = instructions[i].second;

    int id = ids.at(name);

    if (instruction.find("at ") == 0) {
      // Case 1: A = (x, y)
      auto position = parse_coords(instruction.substr(3));

      matrix[i][id] = 1;
      matrix[i][n] = position.first;
      matrix[i][n + 1] = position.second;

    } else if (instruction.find("between ") == 0) {
      // Case 2: 2A - B - C = 0
      std::string position = instruction.substr(8);
      int pos = position.find(" and ");

      std::string name1 = position.substr(0, pos);
      std::string name2 = position.substr(pos + 5);

      matrix[i][id] += 2;
      matrix[i][ids.at(name1)] -= 1;
      matrix[i][ids.at(name2)] -= 1;

    } else {
      // Case 3: A - B = (dx, dy)
      int pos = instruction.find(" from ");

      auto displacement = parse_coords(instruction.substr(0, pos));
      std::string ref = instruction.substr(pos + 6);

      matrix[i][id] += 1;
      matrix[i][ids.at(ref)] -= 1;

      matrix[i][n] = displacement.first;
      matrix[i][n + 1] = displacement.second;
    }
  }

  // Solve the linear system
  std::vector<int> pivot = gaussian(matrix, n);

  // Check for inconsistent equations
  for (int i = 0; i < m; i++) {
    bool zero = true;

    for (int j = 0; j < n; j++) {
      if (std::abs(matrix[i][j]) > EPS) {
        zero = false;
        break;
      }
    }

    if (zero && (std::abs(matrix[i][n]) > EPS || std::abs(matrix[i][n + 1]) > EPS)) {
      throw std::runtime_error("Inconsistent system");
    }
  }

  // Find X
  int target = ids.at("X");
  int row = pivot[target];
  if (row == -1) {
    throw std::runtime_error("X is a free variable");
  }

  // Check whether X depends on free variables
  for (int j = 0; j < n; j++) {
    if (pivot[j] == -1 && std::abs(matrix[row][j]) > EPS) {
      throw std::runtime_error("X is not uniquely determined");
    }
  }

  // Extract both coordinates
  long long x = std::llround(matrix[row][n]);
  long long y = std::llround(matrix[row][n + 1]);

  std::cout << x << "," << y << '\n';
  return 0;
}