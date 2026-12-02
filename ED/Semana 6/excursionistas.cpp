// Excursionistas atrapados
// ------------------------

#include <iostream>
#include <utility>
#include <algorithm>
#include "bintree.h"

using namespace std;


// Primera componente del par: número de equipos de rescate necesarios
// Segunda componente del par: máximo número de personas rescatables por
//   un equipo.
pair<int, int> excursionistas(const BinTree<int> &arbol) {
  if (arbol.empty()) {
    // Si el árbol es vacío, no hacen falta equipos de rescate, y no
    // hay nadie a quién rescatar.
    return {0, 0};
  } else {
    // Llamamos recursivamente al hijo izquierdo y al derecho
    auto [num_equipos_iz, max_rescates_iz] = excursionistas(arbol.left());
    auto [num_equipos_dr, max_rescates_dr] = excursionistas(arbol.right());

    if (num_equipos_iz == 0 && num_equipos_dr == 0) {
      // Si no hacen falta equipos de rescate en ninguno de los subárboles,
      // miramos si hay excursionistas atrapados en la raíz.
      if (arbol.root() == 0) {
        // Si no los hay, no hace falta ningún equipo más
        return {0, 0};
      } else {
        // Si los hay, entonces necesitamos un equipo, y ese equipo
        // rescata a `arbol.root()` excursionistas.
        return {1, arbol.root()};
      }
    } else {

      // Por el contrario, si hace falta un equipo de rescate en al menos
      // uno de los hijos, ese equipo también rescatará a los posibles
      // excursionistas que haya en la raíz del árbol. Por tanto, el
      // número de equipos que necesitamos es la suma de la cantidad de 
      // equipos que necesito para cada subárbol.
      return { num_equipos_iz + num_equipos_dr,
            max(max_rescates_iz, max_rescates_dr) + arbol.root()};
    }
  }
}



void tratar_caso() {
  BinTree<int> t = read_tree<int>(cin);
  auto [num_equipos, max_excursionistas] = excursionistas(t);
  cout << num_equipos << " " << max_excursionistas << "\n";
}

int main() {
  int num_casos;
  cin >> num_casos;

  for (int i = 0; i < num_casos; i++) {
    tratar_caso();
  }

  return 0;
}