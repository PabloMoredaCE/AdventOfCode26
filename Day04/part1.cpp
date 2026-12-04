#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::ifstream file("barcodes.txt");
    std::string line;

    int total = 0;

    while (std::getline(file, line)) {

      // Find the shortest valid pattern

      for (int size = 1; size <= line.size(); size++) {

        std::string pattern(size, '?');

        bool valid = true;

        for (int i = 0; i < line.size(); i++) {

          // Ignore question marks
          if(line[i] == '?') { continue; }

          // Calculate the corresponding pattern index
          int index = i % size;

          if (pattern[index] == '?') {
            // Assign the current color
            pattern[index] = line[i];
          }
          else if (pattern[index] != line[i]) {
            // Mark the pattern as invalid
            valid = false;
            break;
          }

          // Check for conflicting colors

        }

      if(valid) {
        total += size;
        break;
      }
    }
  }

    std::cout << total << '\n';
    return 0;
}