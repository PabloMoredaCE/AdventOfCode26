#include <fstream>
#include <iostream>
#include <string>

int main() {

  std::ifstream path("path.txt");
  std::string loop = "roygbv";
  std::string recorrido; 
  std::getline(path, recorrido);

  int num = 0;
  int total = 0;
  bool encontrado{false};

  for(int i = 0; i < recorrido.size(); i++) {
    encontrado = false;
    while (!encontrado) {
      num = (num + 1) % 6;
      total++;

      if (recorrido[i] == loop[num]) { encontrado = true; }
    }
  }

  std::cout << total << '\n';
  return 0;
}