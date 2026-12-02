// -------------------------------------------------------------------------------- 
// Algoritmo Tree sort
// -------------------------------------------------------------------------------- 
// Método de ordenación que consiste en añadir los elementos del vector que se
// quiere ordenar en un ABB, y luego recorrer ese ABB en inorden para obtener
// los elementos en orden ascendente.
//
// Como el vector puede tener duplicados, y en un ABB solo es posible tener
// cada clave una única vez, tenemos que indicar, para cada clave del ABB,
// cuántas veces aparece en el vector original. Por este motivo, tenemos un
// diccionario que asocia claves con multiplicidades, es decir, para cada clave
// se indica el número de veces que aparece esa clave en el vector original.

#include <iostream>
#include <vector>
#include <iterator>
#include <map>

using namespace std;

// --------------------------------------------------------------------------------
// Versión 1. Utiliza la clase MapTree vista en teoría
// --------------------------------------------------------------------------------
// Coste: O(N^2) en el caso peor, donde N es la longitud del vector de entrada.
//
// La inserción en un ABB tiene coste O(S) en el caso peor (ABB degenerado),
// donde S es el tamaño del ABB. Como hacemos N inserciones sobre un ABB que va
// creciendo con cada inserción, el coste del primer bucle es O(N^2).
//
// El coste del segundo bucle (recorrido del diccionario) es O(N), porque el
// cuerpo del bucle interno se ejecuta tantas veces como elementos tiene la
// lista (la variable `pos` va incrementándose desde 0 hasta la longitud del
// vector.
//
// Total: O(N^2 + N) = O(N^2)
template <typename T>
void tree_sort(vector<T> &lista) {
  // Introducimos los elementos en el diccionario
  MapTree<T, int> dicc;
  for (const T &x : lista) {
    // Para cada elemento del vector, aumentamos la multiplicidad de ese
    // elemento. Ten en cuenta que si `x` no existe en el diccionario, la
    // operación `dicc[x]` crea una nueva entrada asociada al valor 0, y luego
    // el operador ++ incrementa ese valor, consiguiendo la multiplicidad de 1.
    dicc[x]++;
  }

  // Ahora recorremos el diccionario en orden ascendente de clave y sobreescribimos
  // el vector con los elementos en orden ascendente.
  int pos = 0;
  for (const auto &entrada : dicc) {
    for (int i = 0; i < entrada.value; i++) {
      lista[pos] = entrada.key;
      pos++;
    }
  }
}

// --------------------------------------------------------------------------------
// Versión 2. Utiliza la clase map de la biblioteca estándar de C++
// --------------------------------------------------------------------------------
// Coste: O(N log N) en el caso peor, donde N es la longitud del vector de
// entrada.
//
// En este caso, la clase `map` utiliza ABB que se reequilibran automáticamente,
// por lo que la inserción tiene coste O(log S) en el caso peor (ABB
// degenerado), donde S es el tamaño del ABB. Como hacemos N inserciones sobre
// un ABB que va creciendo con cada inserción, el coste del primer bucle es O(N
// log N).
//
// El coste del segundo bucle (recorrido del diccionario) es O(N), porque el
// cuerpo del bucle interno se ejecuta tantas veces como elementos tiene la
// lista (la variable `pos` va incrementándose desde 0 hasta la longitud del
// vector.
//
// Total: O(N log N + N) = O(N log N)
template <typename T>
void tree_sort_2(vector<T> &lista) {
  // Introducimos los elementos en el diccionario
  map<T, int> dicc;
  for (const T &x : lista) {
    // Para cada elemento del vector, aumentamos la multiplicidad de ese
    // elemento. Ten en cuenta que si `x` no existe en el diccionario, la
    // operación `dicc[x]` crea una nueva entrada asociada al valor 0, y luego
    // el operador ++ incrementa ese valor, consiguiendo la multiplicidad de 1.
    dicc[x]++;
  }

  // Ahora recorremos el diccionario en orden ascendente de clave y sobreescribimos
  // el vector con los elementos en orden ascendente.
  int pos = 0;
  for (const auto &entrada : dicc) {
    for (int i = 0; i < entrada.second; i++) {
      lista[pos] = entrada.first;
      pos++;
    }
  }
}

int main() {
  vector<int> l = {5, 1, 7, 8, 3, 2, 9, 2, 7, 7, 1};

  tree_sort(l);

  copy(l.begin(), l.end(), ostream_iterator<int>(cout, " "));
  cout << endl;
  return 0;
}