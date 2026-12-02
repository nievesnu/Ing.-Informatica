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
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <vector>
#include <list>
#include <utility>
#include <queue>
// Añade los #include que necesites

using namespace std;

/*
 * Implementación del TAD Restaurante
 */
 

class Restaurante {
private:  
  // Coloca aquí los atributos y métodos privados de la clase.
  unordered_map<int, map<string, int>> mesas;
  list<pair<int, string>> pedidos_cocina;


public:
  // ¡No olvides el coste de las operaciones!
//coste O(1) busca e inseta en unordered
  void nueva_mesa(int num) {
    if(mesas.count(num)) throw domain_error("Mesa ocupada");
    mesas[num];
  }
  //it->second[plato]++; esto tiene coste logaritmico por tanto si se a;aden platos iguales 
  //el costo en el peor caso sera de O(logN) con n siendo numero de platos
  void nuevo_pedido(int mesa, string plato) {
    auto it = mesas.find(mesa);
    if(it == mesas.end()) throw domain_error("Mesa vacia");    
    pedidos_cocina.push_back({mesa, plato});
    it->second[plato]++;
  }
  //coste O(logn) igual q el anterior al borrar platos del mapa o restar el coste es log
  pair<int, string> servir() {
    if(pedidos_cocina.empty()) throw domain_error("No hay pedidos pendientes");
    
    auto [num, plato] = pedidos_cocina.front();
    pedidos_cocina.pop_front();

    auto &platos_mesa = mesas[num];
    platos_mesa[plato]--;
        
    if (platos_mesa[plato] == 0) { //CUIDAO HAY Q ELIMINAR EL PLATO SI NO QUEDAN
        platos_mesa.erase(plato);
    }

    return {num, plato};
  }
  //coste O(n) recorre el mapa de mesa para hacer el pushback al vector
  vector<string> que_falta(int mesa) const {
    auto it_mesa = mesas.find(mesa);
    if (it_mesa == mesas.end()) throw domain_error("Mesa vacia");

    vector<string> comanda;
    for (const auto &par : it_mesa->second) { //parfirst es el nombre y par second la cantidad
        comanda.push_back(par.first);
    }
    
    return comanda;
  }
//coste O(n) en el peor caso donde n es el num de pedidos q falta porq el mas reciente esta al ppio y se recorre al reves
  void cancelar_pedido(int mesa, const string &plato) {
    auto it_mesa = mesas.find(mesa);
    if(it_mesa == mesas.end()) throw domain_error("Mesa vacia");
    if (it_mesa->second.count(plato) == 0) throw domain_error("Producto no pedido por la mesa");

    auto it_cocina = pedidos_cocina.end();
    while (it_cocina != pedidos_cocina.begin()) {
        it_cocina--;        
        auto [num, pl] = *it_cocina;
        if (num == mesa && plato == pl) {
            pedidos_cocina.erase(it_cocina); 
            it_mesa->second[plato]--;
            if (it_mesa->second[plato] == 0) {
                it_mesa->second.erase(plato);
            }
            return; 
        }
    }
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