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
  Apellidos y nombre: _________________________________
*/
//@ </answer>


#include <iostream>
#include <fstream>
#include <utility>
#include <vector>
#include <stdexcept>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <list>
// Añade los include que necesites
using namespace std;

//@ <answer>
class SistemaBatallas {
public:
  // Implementa aquí las funciones pedidas.
  // ¡No te olvides del coste de cada una de ellas!
//coste o(1)
  void aparece_villano(const string &nombre_villano, int puntos_vida, int ataque) {
    auto it = villanos.find(nombre_villano);
    if(it != villanos.end()) throw invalid_argument(" Personaje ya existente");
    villanos[nombre_villano] = {puntos_vida, ataque};
    turnos.push_back({nombre_villano, puntos_vida});
  }
//coste o(1)
  void aparece_heroe(const string &nombre_heroe, int puntos_vida) {
    if(heroes.count(nombre_heroe)) throw invalid_argument("Personaje ya existente");
    heroes[nombre_heroe] = puntos_vida;
    //ataques[nombre_heroe] = {}
    turnos.push_back({nombre_heroe, puntos_vida});
  }
//coste o(logA) a el numero de ataques a insertar en el set
  void aprende_ataque(const string &nombre_heroe, const string &nombre_ataque, int valor) {
    auto it = heroes.find(nombre_heroe);
    if(it == heroes.end()) throw invalid_argument("invalid_argument");
    auto resultado = ataques[nombre_heroe].insert({nombre_ataque, valor});
    if (!resultado.second) { //si no se pueede insertar en el set es pq ya existe y da false entonces hacmeos el doamin error
        throw invalid_argument("Ataque repetido");
    }
  }
//coste o(A) a siendo el numero de ataques recorre todo el set para volcarlo al vector visita todos los a 1 vez 
  vector<pair<string, int>> mostrar_ataques(const string &nombre_heroe) const {
    auto it_h = heroes.find(nombre_heroe);
    if(it_h == heroes.end()) throw invalid_argument("Heroe inexistente");
    auto it = ataques.find(nombre_heroe);
    if(it == ataques.end()) return {};
    return vector<pair<string, int>>(it->second.begin(), it->second.end());    
  }

//coste o(A) a siendo el numero de pares recorre todo el vector y los devuelve, visita todos 1 vez 
  vector<pair<string, int>> mostrar_turnos() const {
    return vector<pair<string, int>>(turnos.begin(), turnos.end());
  }
//coste o(N) pq recorre la lista de los turnos para actualizar la vida del villano 
  bool villano_ataca(const string &nombre_villano, const string &nombre_heroe) {
    auto it_v = villanos.find(nombre_villano);
    if(it_v == villanos.end()) throw invalid_argument("Villano inexistente");
    auto it_h = heroes.find(nombre_heroe);
    if(it_h == heroes.end()) throw invalid_argument("Heroe inexistente");
    auto [n, v] = turnos.front();
    if(n != nombre_villano) throw invalid_argument("No es su turno");

    
    it_h->second -= it_v->second.second;

    for (auto &t : turnos) {
        if (t.first == nombre_heroe) {
            t.second = it_h->second;
        }
    }

    turnos.push_back(turnos.front()); 
    turnos.pop_front();

    if(it_h->second <= 0){
        heroes.erase(it_h);
        ataques.erase(nombre_heroe);
        auto i = turnos.begin();
        while (i != turnos.end()) {
            if (i->first == nombre_villano) {
                i = turnos.erase(i);
            } else {
                i++;
            }
        }   
        return true;
    }else return false;

  }
//coste o(N) pq recorre la lista de los turnos para actualizar la vida del heroe 
  bool heroe_ataca(const string &nombre_heroe, const string &nombre_ataque, const string &nombre_villano) {
    auto it_v = villanos.find(nombre_villano);
    if(it_v == villanos.end()) throw invalid_argument("Villano inexistente");
    auto it_h = ataques.find(nombre_heroe);
    if(it_h == ataques.end()) throw invalid_argument("Heroe inexistente");
    auto [n, v] = turnos.front();
    if(n != nombre_heroe) throw invalid_argument("No es su turno");
    auto it_ataques = ataques.find(nombre_heroe);
    int valor = -1;
    if (it_ataques != ataques.end()) {
        for (const auto &par : it_ataques->second) {
            if (par.first == nombre_ataque) {
                valor = par.second;
                break;
            }
        }
    }
    if (valor == -1) throw invalid_argument("Ataque no aprendido");

    it_v->second.first -= valor;

    for (auto &t : turnos) {
        if (t.first == nombre_villano) {
            t.second = it_v->second.first;
        }
    }

    turnos.push_back(turnos.front()); 
    turnos.pop_front();

    if (it_v->second.first <= 0){
        villanos.erase(it_v);
        auto i = turnos.begin();
        while (i != turnos.end()) {
            if (i->first == nombre_heroe) {
                i = turnos.erase(i);
            } else {
                i++;
            }
        }
        return true;

    }else return false;
  }

private:
  
  // Añade los atributos y métodos privados que necesites
  typedef struct InfoHeroe{

  };
  unordered_map<string, pair<int, int>> villanos; //nombre vida ataque
  unordered_map<string, int> heroes; //nombre y vida
  unordered_map<string, set<pair<string, int>>> ataques; //nombre ataque y dano
  list<pair<string, int>> turnos; //nombre, puntos vida

};

//@ </answer>


// ----------------------------------------------------------
// No modificar nada a partir de esta línea
// ----------------------------------------------------------

bool tratar_caso() {
  SistemaBatallas sb;
  string comando;
  cin >> comando;
  if (cin.eof()) return false;

  while (comando != "FIN") {
    try {
      if (comando == "aparece_villano") {
        string nombre;
        int puntos, ataque;
        cin >> nombre >> puntos >> ataque;
        sb.aparece_villano(nombre, puntos, ataque);
      } else if (comando == "aparece_heroe") {
        string nombre; int puntos;
        cin >> nombre >> puntos;
        sb.aparece_heroe(nombre, puntos);
      } else if (comando == "aprende_ataque") {
        string nombre; string ataque; int valor;
        cin >> nombre >> ataque >> valor;
        sb.aprende_ataque(nombre, ataque, valor);
      } else if (comando == "mostrar_ataques") {
        string nombre;
        cin >> nombre;
        vector<pair<string, int>> ataques = sb.mostrar_ataques(nombre);
        cout << "Ataques de " << nombre << "\n";
        for (const auto &[at, v] : ataques) {
          cout << at << " " << v << "\n";
        }
      } else if (comando == "mostrar_turnos") {
        vector<pair<string, int>> turnos = sb.mostrar_turnos();
        cout << "Turno:" << "\n";
        for (const auto &[nombre, pv] : turnos) {
          cout << nombre << " " << pv << "\n";
        }
      } else if (comando == "villano_ataca") {
        string villano, heroe;
        cin >> villano >> heroe;
        bool derrotado = sb.villano_ataca(villano, heroe);
        cout << villano << " ataca a " << heroe << "\n";
        if (derrotado) {
          cout << heroe << " derrotado\n";
        }
      } else if (comando == "heroe_ataca") {
        string heroe, ataque, villano;
        cin >> heroe >> ataque >> villano;
        bool derrotado = sb.heroe_ataca(heroe, ataque, villano);
        cout << heroe << " ataca a " << villano << "\n";
        if (derrotado) {
          cout << villano << " derrotado\n";
        }
      }
    } catch (invalid_argument &e) {
      cout << "ERROR: " << e.what() << "\n";
    }
    cin >> comando;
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
