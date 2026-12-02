#include <iostream>
#include <fstream>
#include <stdexcept>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <set>


using namespace std;

class MisteriosDePekin {
public:
  // O(1)
  MisteriosDePekin(const string &culpable): culpable(culpable) {
    sosps.insert(culpable);		// O(1), porque el conjunto sosps está vacío
  }

  // O(log S), S es el número de sospechosos
  void anyadir_rasgo(const string &sospechoso, const string &rasgo) {
    if (!jugadores.empty()) {   // O(1)
      throw domain_error("Juego ya empezado");
    }
    rasgos[rasgo].insert(sospechoso);   // O(1)
    sosps.insert(sospechoso);           // O(log S)
  }


  // O(S), S es el número de sospechosos
  vector<string> sospechosos() const {
    vector<string> result(sosps.begin(), sosps.end());
    return result;
  }

  // O(1)
  void nuevo_jugador(const string &nombre) {
    if (jugadores.count(nombre)) {      // O(1)
      throw domain_error("Jugador existente");
    }

    jugadores.insert({nombre, {}});     // O(1)
  }

  // O(SR) donde SR es el conjunto de sospechosos que tienen el rasgo
  void jugador_descarta(const string &jugador, const string &rasgo) {

    InfoJugador &ij = buscar_jugador(jugador);     // O(1)
    auto it_rasgos = rasgos.find(rasgo);      // O(1)
    if (it_rasgos != rasgos.end()) {
      for (const string &sospechoso : it_rasgos->second) {  // SR veces ==> O(SR)
        ij.insert(sospechoso); // O(1)
      }
    }
  }


  // O(1)
  bool jugador_enganyado(const string &jugador) const {
    return buscar_jugador(jugador).count(culpable);
  }

  // O(1)
  bool puede_detener_culpable(const string &jugador) const {
    const InfoJugador &descartados = buscar_jugador(jugador); // O(1)
    return !descartados.count(culpable) && descartados.size() == sosps.size() - 1;    // O(1)
  }


private:

  using InfoJugador = unordered_set<string>;
  unordered_map<string, unordered_set<string>> rasgos;
  set<string> sosps;
  string culpable;
  unordered_map<string, InfoJugador> jugadores;
  
  // O(1)
  InfoJugador &buscar_jugador(const string &nombre) {
    auto it = jugadores.find(nombre);   // O(1)
    if (it == jugadores.end()) {
      throw domain_error("Jugador no existente");
    } else {
      return it->second;
    }
  }

  // O(1)
  const InfoJugador &buscar_jugador(const string &nombre) const {
    auto it = jugadores.find(nombre);   // O(1)
    if (it == jugadores.end()) {
      throw domain_error("Jugador no existente");
    } else {
      return it->second;
    }
  }
};

bool tratar_caso() {
  // Implementa aquí el código para tratar un caso de prueba
  // Devuelve false si no se puede leer el caso de prueba porque
  // se ha encontrado el fin de fichero. Devuelve true en caso contrario
  string culpable;
  cin >> culpable;

  if (cin.eof()) return false;

  MisteriosDePekin mp(culpable);
  cout << "OK" << endl;

  string comando;
  cin >> comando;

  while (comando != "FIN") {
    try {
      if (comando == "anyadir_rasgo") {
        string sospechoso, rasgo;
        cin >> sospechoso >> rasgo;
        mp.anyadir_rasgo(sospechoso, rasgo);
        cout << "OK" << endl;
      } else if (comando == "sospechosos") {
        bool primero = true;
        for (const string &s : mp.sospechosos()) {
          cout << (primero ? "" : " ") << s;
          primero = false;
        }
        cout << endl;
      } else if (comando == "nuevo_jugador") {
        string nombre;
        cin >> nombre;
        mp.nuevo_jugador(nombre);
        cout << "OK" << endl;
      } else if (comando == "jugador_descarta") {
        string nombre; string rasgo;
        cin >> nombre >> rasgo;
        mp.jugador_descarta(nombre, rasgo);
        cout << "OK" << endl;
      } else if (comando == "jugador_enganyado") {
        string nombre;
        cin >> nombre;
        bool enganyado = mp.jugador_enganyado(nombre);
        cout << nombre << (enganyado ? "" : " no") << " ha sido enganyado" << endl;
      } else if (comando == "puede_detener_culpable") {
        string nombre;
        cin >> nombre;
        bool puede = mp.puede_detener_culpable(nombre);
        cout << nombre << (puede ? "" : " no") << " puede detener al culpable" << endl;
      }
    } catch (exception &e) {
      cout << "ERROR: " << e.what() << endl;
    }

    cin >> comando;
  }

  cout << "---" << endl;

  return true;
}

int main() {
#ifndef DOMJUDGE
  std::ifstream in("sample.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif
  
  while (tratar_caso()) {  }

#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif
  return 0;
}
