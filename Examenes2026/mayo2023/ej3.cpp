/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ---------------------------------------------------
 *              Facultad de Informática
 *         Universidad Complutense de Madrid
 * ---------------------------------------------------
 */
 
 /*
 * MUY IMPORTANTE: Para realizar este ejercicio solo podéis
 * modificar el código contenido entre las etiquetas <answer>
 * y </answer>. Toda modificación fuera de esas etiquetas está
 * prohibida, pues no se tendrá en cuenta para la corrección.
 *
 * Tampoco esta permitido modificar las líneas que contienen
 * las etiquetas <answer> y </answer>, obviamente :-)
 */

//@ <answer>
/*
  Apellidos y nombre: 
*/
//@ </answer>

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <utility>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <list>
// Añade los #include que necesites

using namespace std;

// Implementa los métodos pedidos aquí, dentro de la definición de la clase.
//@ <answer>
class TiendaCamisetas {
public:

  //
  // ¡No te olvides del coste de las operaciones!
  //
// Coste: O(1)
  TiendaCamisetas() {}
// Coste: O(1)
  void inserta_izquierda(const string &color) {
    // Implementar
    lista_camis.push_front(color);
    camisetas[color]++;
  }
// Coste: O(1)
  void inserta_derecha(const string &color) {
    // Implementar
    lista_camis.push_back(color);
    camisetas[color]++;
  }
// Coste: O(1)
  void compra_izquierda() {
    // Implementar
    if(lista_camis.empty()) throw domain_error("Tienda sin camisetas");
    string color = lista_camis.front();
    lista_camis.pop_front();
    camisetas[color]--;
    if(camisetas[color] == 0) camisetas.erase(color);
    
  }
// Coste: O(1)
  void compra_derecha() {
    // Implementar
    if(lista_camis.empty()) throw domain_error("Tienda sin camisetas");
    string color = lista_camis.back();
    lista_camis.pop_back();
    camisetas[color]--;
    if(camisetas[color] == 0) camisetas.erase(color);
  }
// Coste: O(2N) hace el recorrido de toda la lista de camisetas en el peor caso
  pair<int, string> pregunta() const {
    // Implementar
    if(lista_camis.empty()) return {-1, ""};

    int sumadorizq = 0;
    bool encontrado_izq = false;
    auto i = lista_camis.cbegin();

    while(i != lista_camis.cend() && !encontrado_izq){
        sumadorizq++;
        if (camisetas.at(*i) == 1) { 
            encontrado_izq = true;
        }
        i++;
    }

    int sumadorder = 0;
    bool encontrado_der = false;
    auto j = lista_camis.crbegin();

    while(j != lista_camis.crend() && !encontrado_der){
        sumadorder++; 
        if (camisetas.at(*j) == 1) { 
            encontrado_der = true;
        }
        j++;
    }

    if (!encontrado_izq && !encontrado_der) {
        return {-1, ""};
    }

    if(sumadorizq > sumadorder) return {sumadorder, "DERECHA"};
    else if(sumadorizq < sumadorder) return {sumadorizq, "IZQUIERDA"};
    else return {sumadorizq, "CUALQUIERA"};
    
  }

private:
  // Atributos privados de la clase
  unordered_map<string, int> camisetas; //color de la camiseta cantidad de camisetas;
  list<string> lista_camis; //camisetas

};
//@ </answer>


// Función para tratar un caso de prueba
bool tratar_caso() {
  TiendaCamisetas tc;

  string op; cin >> op;
  if (cin.eof()) return false;

  while (op != "FIN") {
    try {
      if (op == "inserta_izquierda") {
        string color; cin >> color;
        tc.inserta_izquierda(color);
      } else if (op == "inserta_derecha") {
        string color; cin >> color;
        tc.inserta_derecha(color);
      } else if (op == "compra_izquierda") {
        tc.compra_izquierda();
      } else if (op == "compra_derecha") {
        tc.compra_derecha();
      } else if (op == "pregunta") {
        pair<int, string> p = tc.pregunta();
        if (p.first == -1) {
          cout << "NADA INTERESANTE\n";
        } else {
          cout << p.first << " " << p.second << "\n";
        }
      }
    } catch (exception &e) {
      cout << "ERROR: " << e.what() << "\n";
    }
    cin >> op;
  }

  cout << "---\n";

  return true;
}


int main() {
#ifndef DOMJUDGE
  std::ifstream in("sample3.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif


  while (tratar_caso()) { }

#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif
  return 0;
}