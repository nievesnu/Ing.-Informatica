#include <iostream>
#include <fstream>
#include <stdexcept>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <list>

using namespace std;

class MisteriosDePekin {
public:
    // O(1)
    MisteriosDePekin(const string &culpable): culpable(culpable) {
        sosps.insert(culpable);   // O(1), porque el conjunto sosps está vacío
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

        // Al crearse un jugador nuevo, sus descartes están vacíos.
        // Si solo hay 1 sospechoso total (el culpable), descartes (0) == sosps.size() - 1 (0).
        // Y no contiene al culpable. Por tanto, empieza siendo ganador potencial de inmediato.
        if (sosps.size() - 1 == 0) {
            listado_ganadores.push_back(nombre);
            auto it = --listado_ganadores.end();
            jugadores.insert({nombre, {{}, true, it}}); // O(1)
        } else {
            jugadores.insert({nombre, {{}, false, listado_ganadores.end()}}); // O(1)
        }
    }

    // O(SR) donde SR es el número de sospechosos que tienen el rasgo
    void jugador_descarta(const string &jugador, const string &rasgo) {
        InfoJugador &ij = buscar_jugador(jugador);     // O(1)
        
        auto it_rasgos = rasgos.find(rasgo);      // O(1)
        if (it_rasgos != rasgos.end()) {
            for (const string &sospechoso : it_rasgos->second) {  // SR veces ==> O(SR)
                ij.descartados.insert(sospechoso); // O(1) en promedio
            }
        }

        bool ganador = !ij.descartados.count(culpable) && ij.descartados.size() == sosps.size() - 1;

        if (ganador && !ij.puedeganar) {
            listado_ganadores.push_back(jugador);
            ij.it_lista = --listado_ganadores.end();
            ij.puedeganar = true;
        } else if (!ganador && ij.puedeganar) {
            listado_ganadores.erase(ij.it_lista);
            ij.it_lista = listado_ganadores.end();
            ij.puedeganar = false;
        }
    }

    // O(1)
    bool jugador_enganyado(const string &jugador) const {
        return buscar_jugador(jugador).descartados.count(culpable);
    }

    // O(1)
    bool puede_detener_culpable(const string &jugador) const {
        return buscar_jugador(jugador).puedeganar; // O(1)
    }

    //O(G) donde G es el número de ganadores 
    vector<string> ganadores_potenciales() const {
        return vector<string>(listado_ganadores.begin(), listado_ganadores.end());
    }

private:
    struct InfoJugador {
        unordered_set<string> descartados;
        bool puedeganar;
        list<string>::iterator it_lista; // Guarda la posición exacta en la lista cronológica para borrados O(1)
    };

    unordered_map<string, unordered_set<string>> rasgos;
    set<string> sosps;
    string culpable;
    unordered_map<string, InfoJugador> jugadores;
    list<string> listado_ganadores; // Estructura auxiliar lineal para mantener el orden cronológico
    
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
            } else if (comando == "ganadores_potenciales") {
                vector<string> gp = mp.ganadores_potenciales();
                bool primero = true;
                for (const string &g : gp) {
                    cout << (primero ? "" : " ") << g;
                    primero = false;
                }
                cout << endl;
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