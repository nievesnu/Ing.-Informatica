// Colas en el supermercado
// ------------------------
// Estructuras de datos

// Añade los #include que creas necesarios

#include <iostream>
#include <fstream>
#include <list>
#include <vector>
#include <map>
#include <unordered_map>
#include <queue>
#include <algorithm>
#include <list>
#include <set>

using namespace std;

class Supermercado {
public:
  Supermercado(int num_colas) {
    cajas.resize(num_colas);
  }
    // Coste: O(1) insercion de datos en unordered
  void nuevo_cliente(const string &dni, int num_cola) {
    if (num_cola < 0 || num_cola >= (int)cajas.size()) throw domain_error("Cola inexistente");
    if (clientes.count(dni) > 0) throw domain_error("Cliente duplicado");
    
    cajas[num_cola].push_back(dni);
    
    auto it = --cajas[num_cola].end();

    clientes[dni] = {num_cola, it};
  }
    // Coste: O(1) insercion y busqueda de datos en unordered
  void cambiar_cola(const string &dni, int num_cola) {
    if (num_cola < 0 || num_cola >= (int)cajas.size()) throw domain_error("Cola inexistente");
    
    auto it_c = clientes.find(dni);
    if (it_c == clientes.end()) throw domain_error("Cliente inexistente");
    
    int antigua = it_c->second.first;
    auto it_lista = it_c->second.second;
    
    if(antigua == num_cola) return;
    
    cajas[antigua].erase(it_lista);
    cajas[num_cola].push_back(dni);
    
    auto it = --cajas[num_cola].end();
    it_c->second = {num_cola, it};
  }
    // Coste: O(1) consulta y busqueda de datos en unordered
  int consultar_cliente(const string &dni) const {
    auto it_c = clientes.find(dni);
    if (it_c == clientes.end()) throw domain_error("Cliente inexistente");
    return it_c->second.first;
  }
    //el coste o(1) acceso al vector y una comprobacion 
  int cuantos_en_cola(int num_cola) const {
    if (num_cola < 0 || num_cola >= (int)cajas.size()) throw domain_error("Cola inexistente");
    return cajas[num_cola].size();
  }
//coste o(N) n es el numero de clientes pero hay q devolver la lista del ultimo al primero
  vector<string> clientes_en_cola(int num_cola) const {
    if (num_cola < 0 || num_cola >= (int)cajas.size()) throw domain_error("Cola inexistente");

    vector<string> resultado;
    auto it = cajas[num_cola].end();
    while (it != cajas[num_cola].begin()) {
        --it;
        resultado.push_back(*it); // Lo guardamos
    }  
    return resultado;
  }

private:
    vector<list<string>> cajas;
    unordered_map<string, pair<int, list<string>::iterator>> clientes;
};


bool tratar_caso() {
  int num_colas;
  cin >> num_colas;


  if (cin.eof()) return false;

  Supermercado sup(num_colas);

  string comando;
  cin >> comando;
  while (comando != "FIN") {
    try {
      if (comando == "nuevo_cliente") {
        string dni; cin >> dni;
        int num_cola; cin >> num_cola;
        sup.nuevo_cliente(dni, num_cola);
      } else if (comando == "cambiar_cola") {
        string dni; cin >> dni;
        int num_cola; cin >> num_cola;
        sup.cambiar_cola(dni, num_cola);
      } else if (comando == "consultar_cliente") {
        string dni; cin >> dni;
        int p = sup.consultar_cliente(dni);
        cout << "El cliente " << dni << " esta en la cola " << p << "\n";
      } else if (comando == "cuantos_en_cola") {
        int num_cola; cin >> num_cola;
        int result = sup.cuantos_en_cola(num_cola);
        cout << "En la cola " << num_cola << " hay " << result << " clientes\n";
      } else if (comando == "clientes_en_cola") {
        int num_cola; cin >> num_cola;
        vector<string> lista = sup.clientes_en_cola(num_cola);
        cout << "En la cola " << num_cola << " estan:";
        for (const string &s: lista) {
          cout << " " << s;
        }
        cout << "\n";
      }
    } catch (exception &e) {
      cout << "ERROR: " << e.what() << "\n";
    }
    cin >> comando;
  }

  cout << "---\n";
  return true;
}


int main() {
  while (tratar_caso()) {  }

  return 0;
}
