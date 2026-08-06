// Las torres del desierto
// -----------------------
// Estructuras de datos

// Añade los #include que creas necesarios

#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <set>
#include <vector>
#include <map>

using namespace std;

// Tipo de datos para representar direcciones
// Para hacer referencia a los elementos de este tipo enumerado se utiliza:
//   Direccion::Norte, Direccion::Sur, etc.
enum class Direccion { Norte, Sur, Este, Oeste };

// Operador para leer una dirección desde un flujo de entrada.
// Ejemplo de uso:
//
// Direccion dir;
// cin >> dir;
//
istream & operator>>(istream &is, Direccion &dir) {
  string palabra; is >> palabra;
  if (palabra == "Norte") dir = Direccion::Norte;
  else if (palabra == "Sur") dir = Direccion::Sur;
  else if (palabra == "Este") dir = Direccion::Este;
  else if (palabra == "Oeste") dir = Direccion::Oeste;
  else throw std::domain_error("Lectura de direccion incorrecta");
  return is;
}

class Desierto {
public:
  
  Desierto() { }

  // Coste: O(log N) la insercion de x e y en los sets del map
    void anyadir_torre(const string &nombre, int x, int y) { 
        if (mapa.count(nombre)) throw domain_error("Torre ya existente");
        
        if (por_X.count(x)) {
            auto it = por_X[x].lower_bound({y, ""});
            if (it != por_X[x].end() && it->first == y) {
                throw domain_error("Posicion ocupada");
            }
        }

        mapa[nombre] = {x, y};
        por_X[x].insert({y, nombre});
        por_Y[y].insert({x, nombre});
    } 

    // Coste: O(log N) por la eliminacion de los elementos de set
    void eliminar_torre(const string &nombre) { 
        auto it = mapa.find(nombre);
        if (it == mapa.end()) throw domain_error("Torre no existente");
        
        int x = it->second.first;
        int y = it->second.second;

        por_X[x].erase({y, nombre});
        por_Y[y].erase({x, nombre});
        
        if (por_X[x].empty()) por_X.erase(x);
        if (por_Y[y].empty()) por_Y.erase(y);
        
        mapa.erase(it);
    }

    // Coste: O(log N)
    pair<bool, string> torre_en_posicion(int x, int y) const { 
        auto it_x = por_X.find(x);
        if (it_x != por_X.end()) {
            auto it_set = it_x->second.lower_bound({y, ""});
            if (it_set != it_x->second.end() && it_set->first == y) {
                return {true, it_set->second};
            }
        }
        return {false, ""};
    }

    // Coste: O(1)
    pair<int, int> posicion(const string &nombre) const { 
        auto it = mapa.find(nombre);
        if (it == mapa.end()) throw domain_error("Torre no existente");
        return it->second;
    }
  
    // Coste: O(log N) n siendo los x del set
    string torre_mas_cercana(const string &nombre, const Direccion &dir) const {
        auto it_m = mapa.find(nombre);
        if (it_m == mapa.end()) throw domain_error("Torre no existente");

        int x = it_m->second.first;
        int y = it_m->second.second;

        if (dir == Direccion::Norte) {
            if (!por_X.count(x)) throw domain_error("No hay torres en esa direccion");
            const auto &conjunto = por_X.at(x);
            
            auto it = conjunto.lower_bound({y, ""});
            if (it != conjunto.end()) ++it; 
            
            if (it == conjunto.end()) throw domain_error("No hay torres en esa direccion");
            return it->second;
        } 
        else if (dir == Direccion::Sur) {
            if (!por_X.count(x)) throw domain_error("No hay torres en esa direccion");
            const auto &conjunto = por_X.at(x);
            
            auto it = conjunto.lower_bound({y, ""});
            if (it == conjunto.begin()) throw domain_error("No hay torres en esa direccion");
            --it;
            return it->second;
        } 
        else if (dir == Direccion::Este) {
            if (!por_Y.count(y)) throw domain_error("No hay torres en esa direccion");
            const auto &conjunto = por_Y.at(y);
            
            auto it = conjunto.lower_bound({x, ""});
            if (it != conjunto.end()) ++it; // Avanzamos uno hacia la derecha (mayor X)
            
            if (it == conjunto.end()) throw domain_error("No hay torres en esa direccion");
            return it->second;
        } 
        else { //oeste
            if (!por_Y.count(y)) throw domain_error("No hay torres en esa direccion");
            const auto &conjunto = por_Y.at(y);
            
            auto it = conjunto.lower_bound({x, ""});
            if (it == conjunto.begin()) throw domain_error("No hay torres en esa direccion");
            --it;
            return it->second;
        }
    }

private:
    unordered_map<string, pair<int, int>> mapa; 
    map<int, set<pair<int, string>>> por_X;
    map<int, set<pair<int, string>>> por_Y; 
};


bool tratar_caso() {
  // Implementar.

  string instr;
  cin >> instr;
  
  if (cin.eof()) return false;
  
  Desierto des;
  
  while (instr != "FIN") {
    try {
      if (instr == "anyadir_torre") {
        string nombre;
        int x, y;
        cin >> nombre >> x >> y;
        des.anyadir_torre(nombre, x, y);
      } else if (instr == "eliminar_torre") {
        string nombre;
        cin >> nombre;
        des.eliminar_torre(nombre);        
      } else if (instr == "torre_en_posicion") {
        int x, y;
        cin >> x >> y;
        auto [esta, nombre] = des.torre_en_posicion(x, y);
        if (esta) {
          cout << "SI " << nombre << "\n";
        } else {
          cout << "NO\n";
        }
      } else if (instr == "posicion") {
        string nombre; cin >> nombre;
        auto [x, y] = des.posicion(nombre);
        cout << x << " " << y << "\n";
      } else if (instr == "torre_mas_cercana") {
        string nombre; Direccion dir;
        cin >> nombre >> dir;
        cout << des.torre_mas_cercana(nombre, dir) << "\n";
      }    
    } catch (std::exception &e) {
      cout << e.what() << "\n";
    }
  
    
    cin >> instr;
  }
  
  cout << "---\n";
  
  return true;
}

int main() {
  while (tratar_caso()) {  }

  return 0;
}
