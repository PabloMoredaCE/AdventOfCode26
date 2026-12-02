#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

int main() {

    std::ifstream path("path.txt");
    std::string loop = "roygbv";
    std::string recorrido;
    std::getline(path, recorrido);

    std::unordered_map<char, int> m;

    // Count the occurrences of each color
    for (const auto& c : recorrido) {
        m[c]++;
    }

    int total = 0;
    int num = 0;

    // Traverse the colors in reverse order
    for (int i = 0; i < 6; i++) {

        int next = (6 - i) % 6;

        if (m[loop[next]] > 0) {
          // Distance to the next color
          int distance = (next - num + 6) % 6;
          if (distance == 0) { distance = 6; }

          // First movement and remaining repetitions
          total += distance + (m[loop[next]] - 1) * 6;
          // Update current position
          num = next;
        }
    }

    std::cout << total << '\n';
    return 0;
}