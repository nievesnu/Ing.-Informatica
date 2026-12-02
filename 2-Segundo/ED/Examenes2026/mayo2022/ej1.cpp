/*
 * ---------------------------------------------------------------
 *                 ESTRUCTURAS DE DATOS - EXAMEN FINAL
 * ---------------------------------------------------------------
 *                            Ejercicio 1
 * ---------------------------------------------------------------
 *
 * IMPORTANTE: Para realizar este ejercicio solo es necesario
 * modificar el código contenido entre las etiquetas <answer>
 * y </answer>. Toda modificación fuera de esas etiquetas no se
 * tendrá en cuenta para la corrección.
 *
 * ---------------------------------------------------------------
 */
 
 
//@ <answer>

// Nombre y apellidos: ________________________________________  

//@ </answer>
 

 
#include <iostream>
#include <fstream>
#include <string>
#include <stack>
#include <list>
#include <utility>
#include <stack>

using namespace std;

//@ <answer>

// -------------------------------------------------------------
// Implementa la función pedida aquí.
// Para ello utiliza las librerías de la STL.
//
// No olvides justificar brevemente el coste.
//O(N), donde N es el número de elementos de la lista final reconstruida
//(push, pop, top) tienen un coste constante O(1)
//el recorrido de la lista es uno a uno de todos los elementos por tanto es coste lineal x coste constante q es o(n)
void reconstruir(list<int> &lista) {
    stack<int> pila;

    if(lista.empty()) return;

    auto it = lista.begin();
    while(it != lista.end()){
        if(*it > 0){
            pila.push(-*it);
            it++;
        }else if(*it == 0){
            *it = pila.top();
            pila.pop();
            it++;
        }else{ // x<0
            if(*it != pila.top()){
                *it = pila.top();
            }
            //si es igual es q ya esta en la lista lo saco de la pila y avanzo it q lo hago igual con lo anterior por eso no hago un else sino todo junto
            it++;
            pila.pop();
        }
    }
    while (!pila.empty()) {
        lista.push_back(pila.top());
        pila.pop();
    }
}

//---------------------------------------------------------------
// No modificar nada por debajo de esta línea
// -------------------------------------------------------------
//@ </answer>


// Función que trata un caso de prueba.
bool tratar_caso() {
  int num_elems;
  list<int> lista;
  
  cin >> num_elems;
  if (cin.eof()) return false;
  
  // Leemos lista
  for (int i = 0; i < num_elems; i++) {
    int elem;
    cin >> elem;
    lista.push_back(elem);
  }

  // Llamamos a la función pedida
  reconstruir(lista);
  
  // Imprimimos el resultado
  bool primero = true;
  for (auto x : lista) {
    cout << (primero ? "" : " ") << x;
    primero = false;
  }
  cout << "\n";
    
  return true;
} // tratar_caso


int main() {
#ifndef DOMJUDGE
  std::ifstream in("sample1.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif
  
  while(tratar_caso()) { }

#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
  // Descomentar si se trabaja en Windows
  // system("PAUSE");
#endif
  return 0;
}