#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>


long long find_step(long long index, long long seed_length) {
  long long left = 1;
  long long right = index - seed_length + 1;

  while (left < right) {
    long long mid = left + (right - left) / 2;

    __int128_t total = seed_length + (__int128_t)mid * (mid + 1) / 2;

    // Calculate the string length after step mid

    if (total > index) { right = mid; } else { left = mid + 1; }
  }

  return left;
}

char get_character(const std::string& seed, long long index) {
  while (index >= seed.size()) {
    // Find the step that generated this index
    long long n = find_step(index, seed.size());

    long long previous_length = seed.size() + n * (n - 1) / 2;

    long long offset = index - previous_length;

    // Map index back to its original position
    index = 2 * n - 2 - offset;
  }

  return seed[index];
}

int main() {
  std::ifstream file("password.txt");
  std::string line;
  std::string seed;

  long long start = 0;
  long long length = 0;

  // Seed
  std::getline(file, line);
  std::size_t pos = line.find(':');
  seed = line.substr(pos + 2);

  // Start
  std::getline(file, line);
  pos = line.find(':');
  start = std::stoll(line.substr(pos + 2));
  start += 100000000000000LL;

  // Length
  std::getline(file, line);
  pos = line.find(':');
  length = std::stoi(line.substr(pos + 2));

  std::string password;

  for (long long i = 0; i < length; i++) {
    password += get_character(seed, start - 1 + i);
  }

  std::cout << password << std::endl;
}