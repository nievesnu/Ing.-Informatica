// Wordle numérico
// ---------------
// Estructuras de datos

#include <iostream>
#include <cassert>
#include <fstream>

using namespace std;

const int MAX_ELEMS = 2000;


class Multiconjunto {
public:

  // Implementa las operaciones necesarias.
  // No olvides el coste!
  
private:
  struct Elem {
    int valor;
    int multiplicidad;
  };
  Elem elems[MAX_ELEMS];
  int num_elems;
};


// Función que trata un caso de prueba.
// Devuelve false si se ha leído el 0 que marca el fin de la entrada,
// o true en caso contrario.
bool tratar_caso() {
  // Implementar

  return true;
}

int main() {
  while (tratar_caso()) {  }

  return 0;
}
