#include <iostream>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <list>

using namespace std;

constexpr int MAX_PUNTOS = 15;

class CarnetPuntos {
public:
  CarnetPuntos(): conductores_por_puntos(MAX_PUNTOS + 1) { }

  // O(1)
  void nuevo(const string &dni) {
    if (conductores.count(dni)) {  // O(1)
      throw domain_error("Conductor duplicado");
    }
    conductores_por_puntos[15].push_front(dni);  // O(1)
    conductores.insert({dni, 
          {15, conductores_por_puntos[15].begin() }});  // O(1)
  }

  // O(1)
  void quitar(const string &dni, int puntos) {
    InfoConductor &info_conductor = buscar_conductor(dni);    // O(1)
    int cantidad_antigua = info_conductor.num_puntos;
    info_conductor.num_puntos -= puntos;
    if (info_conductor.num_puntos < 0) info_conductor.num_puntos = 0;
    if (info_conductor.num_puntos != cantidad_antigua) {
      auto it = info_conductor.it_lista;      // O(1)
      conductores_por_puntos[cantidad_antigua].erase(it);    // O(1)
      conductores_por_puntos[info_conductor.num_puntos]
                                    .push_front(dni);  // O(1)
    }
  }

  // O(1)
  int consultar(const string &dni) const {
    return buscar_conductor(dni).num_puntos;  // O(1)
  }

  // O(1)
  int cuantos_con_puntos(int puntos) const {
    if (puntos < 0 || puntos > 15) {
      throw domain_error("Puntos no validos");
    }
    return conductores_por_puntos[puntos].size();      // O(1)
  }

  // O(N), donde N es la cantidad de conductores que tienen la
  // cantidad de puntos pasada como parámetro.
  vector<string> lista_por_puntos(int puntos) const {
    if (puntos < 0 || puntos > 15) {
      throw domain_error("Puntos no validos");
    }
    vector<string> result(conductores_por_puntos[puntos].begin(),
                          conductores_por_puntos[puntos].end()); // O(N)
    return result;
  }

  
  //const list<string> & lista_por_puntos(int puntos) {
  //  if (puntos < 0 || puntos > 15) {
  //    throw domain_error("Puntos no validos");
  //  }
  //  return conductores_por_puntos[puntos];
  //}
  

  
private:
  struct InfoConductor {
    int num_puntos;
    list<string>::iterator it_lista;
  };
  // Para cada conductor, cuántos puntos tiene
  unordered_map<string, InfoConductor> conductores;
  // Para cada cantidad de puntos, cuántos conductores tienen esa cantidad
  vector<list<string>> conductores_por_puntos;


  InfoConductor & buscar_conductor(const string &dni) {
    auto it = conductores.find(dni);
    if (it == conductores.end()) {
      throw domain_error("Conductor inexistente");
    }
    return it->second;
  }

  const InfoConductor & buscar_conductor(const string &dni) const {
    auto it = conductores.find(dni);
    if (it == conductores.end()) {
      throw domain_error("Conductor inexistente");
    }
    return it->second;
  }
};

bool tratar_caso() {
  CarnetPuntos cp;
  string operacion;
  cin >> operacion;

  if (cin.eof()) return false;

  while (operacion != "FIN") {
    try {
      if (operacion == "nuevo") {
        string dni; cin >> dni;
        cp.nuevo(dni);
      } else if (operacion == "quitar") {
        string dni; cin >> dni;
        int num; cin >> num;
        cp.quitar(dni, num);
      } else if (operacion == "consultar") {
        string dni; cin >> dni;
        int result = cp.consultar(dni);
        cout << "Puntos de " << dni << ": " << result << endl;
      } else if (operacion == "cuantos_con_puntos") {
        int p; cin >> p;
        int result = cp.cuantos_con_puntos(p);
        cout << "Con " << p << " puntos hay " << result << endl;
      }
    } catch (exception &e) {
      cout << "ERROR: " << e.what() << endl;
    }
    cin >> operacion;
  }

  cout << "---\n";

  return true;
}

int main() {
  while (tratar_caso()) { }
  return 0;
}
