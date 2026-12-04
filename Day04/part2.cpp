#include <fstream>
#include <iostream>
#include <string>

int main() {
  std::ifstream file("barcodes.txt");
  std::string line;

  int total = 0;
  std::string barcode;

  while (std::getline(file, line)) {
    barcode += line;
  }

  for (int size = 1; size <= barcode.size(); size++) {

    std::string pattern(size, '?');
    bool valid = true;

    for (int i = 0; i < barcode.size(); i++) {
      // Ignore question marks
      if(barcode[i] == '?') { continue; }

      // Calculate the corresponding pattern index
      int index = i % size;

      if (pattern[index] == '?') {
        // Assign the current color
        pattern[index] = barcode[i];
      } else if (pattern[index] != barcode[i]) {
        // Mark the pattern as invalid
        valid = false;
        break;
      }
    }

    if(valid) {
      total += size;
      // Stop at the first valid pattern
      break;
    }
  }

  std::cout << total << '\n';
  return 0;
}