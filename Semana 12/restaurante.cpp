/*
 * ---------------------------------------------------------------
 *                 ESTRUCTURAS DE DATOS - EXAMEN FINAL
 *                   CONVOCATORIA EXTRAORDINARIA
 * ---------------------------------------------------------------
 *                            Ejercicio 3
 * ---------------------------------------------------------------
 */
 

// Nombre y apellidos: ________________________________________  

#include <iostream>
#include <fstream>
#include <cassert>
#include <vector>
#include <utility>
#include <map>
#include <unordered_map>
#include <queue>
#include <algorithm>
#include <list>
#include <set>

// Añade los #include que necesites

using namespace std;

/*
 * Implementación del TAD Restaurante
 */
 

class Restaurante {
private:  
  // Coloca aquí los atributos y métodos privados de la clase.
  map<int, int> mesas; //id de la mesa y numero de comensales
  queue<pair<int, string>> pedidos; // id de la mesa y plato

public:
  // ¡No olvides el coste de las operaciones!

  void nueva_mesa(int num) {
    if(mesas.count(num)) throw domain_error("Mesa ocupada.");
    mesas[num] = 0;        
  }
  
  void nuevo_pedido(int mesa, string plato) {
    if(!mesas.count(mesa)) throw domain_error("Mesa vacia.");
    pedidos.push({mesa, plato});
  }
  
  pair<int, string> servir() {
    if(pedidos.empty()) throw domain_error("No hay pedidos pendientes.");

    auto pedido = pedidos.front(); //coge el priemro
    pedidos.pop();
    return pedido;
  }
  
  vector<string> que_falta(int mesa) const {
    if(!mesas.count(mesa)) throw domain_error("Mesa vacia.");
    set<string> aux;
    queue<pair<int, string>> copia = pedidos; //hago una copia de pedidos

        while (!copia.empty()) {
            auto p = copia.front();
            copia.pop();

            if (p.first == mesa) {
                aux.insert(p.second);
            }
        }

    return vector<string>(aux.begin(), aux.end());
  }
  
  void cancelar_pedido(int mesa, const string &plato) {
    if(!mesas.at(mesa)) throw domain_error("Mesa vacia");
  }
};


//---------------------------------------------------------------
// No modificar nada por debajo de esta línea
// -------------------------------------------------------------


// Función que trata un caso de prueba.
bool tratar_caso() {
  Restaurante r;
  
  string operacion;
  cin >> operacion;
  
  if (cin.eof()) return false;
  
  while (operacion != "FIN") {
    try {
      if (operacion == "nueva_mesa") {
        int n; cin >> n;
        r.nueva_mesa(n);
      } else if (operacion == "nuevo_pedido") {
        int n; cin >> n;
        string p; cin >> p;
        r.nuevo_pedido(n, p);
      } else if (operacion == "cancelar_pedido") {
        int n; cin >> n;
        string p; cin >> p;
        r.cancelar_pedido(n, p);
      } else if (operacion == "servir") {
        pair<int, string> par = r.servir();
        cout << par.second << " " << par.first << "\n";
      } else if (operacion == "que_falta") {
        int n; cin >> n;
        vector<string> platos = r.que_falta(n);
        cout << "En la mesa " << n << " falta:\n";
        for (const string &p : platos) {
          cout << "  " << p << "\n";
        }
      }
    } catch (exception &e) {
      cout << "ERROR: " << e.what() << "\n";
    }
    
    cin >> operacion;
  }
  
  cout << "---\n";
  
  return true;
} // tratar_caso

int main() {
#ifndef DOMJUDGE
  std::ifstream in("sample3.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

  while(tratar_caso()) { }

#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif

  return 0;
}