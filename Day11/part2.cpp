#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>

using Interval = std::pair<long long, long long>;

std::vector<Interval> merge_intervals(std::vector<Interval>& intervals) {
  std::sort(intervals.begin(), intervals.end());

  std::vector<Interval> merged;

  for (const auto& [left, right] : intervals) {
    if (merged.empty() || left > merged.back().second + 1) {
      merged.push_back({left, right});
    } else {
      merged.back().second = std::max(merged.back().second, right);
    }
  }

  return merged;
}

int main() {

  std::ifstream file("registers.txt");
  std::string line;

  std::vector<std::vector<std::string>> instructions;

  while (std::getline(file, line)) {
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string token;

    while (iss >> token) {
      tokens.push_back(token);
    }

    if (!tokens.empty()) {
      instructions.push_back(tokens);
    }
  }

  std::vector<Interval> possible = {{2026, 2026}};

  for (int i = static_cast<int>(instructions.size()) - 1; i >= 0; i--) {
    std::vector<Interval> previous;

    const auto& tokens = instructions[i];

    for (const auto& [left, right] : possible) {

      long long candidate_left;
      long long candidate_right;

      // Reverse the arithmetic operation.
      if (tokens[3] == "+") {
        long long value = std::stoll(tokens[4]);

        candidate_left = left - value;
        candidate_right = right - value;
      } else {
        long long value = std::stoll(tokens[2]);

        candidate_left = value - right;
        candidate_right = value - left;
      }

      if (tokens.size() == 5) {
        previous.push_back({candidate_left, candidate_right});
      } else if (tokens.size() == 9) {
        long long threshold = std::stoll(tokens[8]);

        if (tokens[7] == "<") {
          long long end = std::min(candidate_right, threshold - 1);
          if (candidate_left <= end) { previous.push_back({candidate_left, end}); }

          long long start = std::max(left, threshold);
          if (start <= right) { previous.push_back({start, right}); }

        } else if (tokens[7] == ">") {
          long long start = std::max(candidate_left, threshold + 1);
          if (start <= candidate_right) { previous.push_back({start, candidate_right}); }

          long long end = std::min(right, threshold);
          if (left <= end) { previous.push_back({left, end}); }
        }
      }
    }

    possible = merge_intervals(previous);

    std::cout << "Instruction: " << i << " | Intervals: " << possible.size() << std::endl;
  }

  long long total = 0;

  for (const auto& [left, right] : possible) {
    total += right - left + 1;
  }

  std::cout << total << std::endl;
  return 0;
}