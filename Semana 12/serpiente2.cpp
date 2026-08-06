#include <iostream>
#include <fstream>
#include <cassert>
#include <queue>
#include <unordered_map>
#include <map>
#include <set>
#include <list>
#include <vector>
#include <algorithm>
#include <stdexcept>

using namespace std;

struct Posicion {
    int x, y;
    Posicion(): Posicion(0,0) {}
    Posicion(int x, int y): x(x), y(y) {}

    bool operator==(const Posicion &other) const {
        return x == other.x && y == other.y;
    }
};

// Modificamos InfoSerpiente para guardar el instante en el que consiguió su puntuación actual
struct InfoSerpiente {
    string nombre;
    list<Posicion> cuerpo;
    int puntuacion = 0;
    int por_crecer = 0; 
    int instante_puntuacion = 0; // Para desempatar en el ranking
};

struct InfoManzana {
    int crecimiento;
    int puntuacion;
};

template<>
class std::hash<Posicion> {
public:
    int operator()(const Posicion &p) const {
        return p.x ^ (p.y << 1);
    }
};

enum class Direccion { Norte, Sur, Este, Oeste };

istream &operator>>(istream &in, Direccion &d) {
    string s; in >> s;
    if (s == "N") d = Direccion::Norte;
    else if (s == "S") d = Direccion::Sur;
    else if (s == "E") d = Direccion::Este;
    else if (s == "O") d = Direccion::Oeste;
    return in;
}

enum class Elemento { Manzana, Serpiente, Nada };

ostream &operator<<(ostream &out, const Elemento &e) {
    switch (e) {
        case Elemento::Manzana: out << "MANZANA"; break;
        case Elemento::Serpiente: out << "SERPIENTE"; break;
        case Elemento::Nada: out << "NADA"; break;
    }
    return out;
}

class JuegoSerpiente {
private:
    // Estructura para el Set del Ranking
    struct ItemRanking {
        string nombre;
        int puntuacion;
        int instante;

        // Criterio de ordenación del set (Orden decreciente de puntos, creciente de instante)
        bool operator<(const ItemRanking& other) const {
            if (puntuacion != other.puntuacion) {
                return puntuacion > other.puntuacion; // Mayor puntuación primero
            }
            if (instante != other.instante) {
                return instante < other.instante; // El que lo logró ANTES primero
            }
            return nombre < other.nombre; // Por seguridad/consistencia en el set
        }
    };

    unordered_map<Posicion, Elemento> tablero;
    unordered_map<string, InfoSerpiente> serpientes;
    unordered_map<Posicion, InfoManzana> manzanas;
    
    set<ItemRanking> ranking; // Mantiene las serpientes ordenadas en todo momento
    int contador_tiempo = 0;   // "Reloj" para saber cuándo se consiguen los puntos

public:
    JuegoSerpiente() {}

    void nueva_serpiente(const string &nombre, const Posicion &posicion) {
        if (serpientes.count(nombre)) throw domain_error("Serpiente ya existente");
        if (tablero.count(posicion)) throw domain_error("Posicion ocupada");

        InfoSerpiente s;
        s.nombre = nombre;
        s.cuerpo.push_back(posicion);
        s.puntuacion = 0;
        s.instante_puntuacion = contador_tiempo; // Tiempo inicial

        serpientes[nombre] = s;
        tablero[posicion] = Elemento::Serpiente;

        // Insertamos en el ranking adaptativo
        ranking.insert({nombre, 0, s.instante_puntuacion});
    }

    void nueva_manzana(const Posicion &posicion, int crecimiento, int puntuacion) {
        if (tablero.count(posicion)) throw domain_error("Posicion ocupada");

        InfoManzana m{crecimiento, puntuacion};
        manzanas[posicion] = m; // Nota: tenías un typo aquí ("manzas" o "manzanas"), corregido según tu atributo
        manzanas[posicion] = m;
        tablero[posicion] = Elemento::Manzana;
    }

    int puntuacion(const string &nombre) const {
        auto it = serpientes.find(nombre);
        if (it == serpientes.end()) throw domain_error("Serpiente no existente");
        return it->second.puntuacion;
    }

    bool avanzar(const string &nombre, const Direccion &dir) {
        auto it_s = serpientes.find(nombre);
        if (it_s == serpientes.end()) throw domain_error("Serpiente no existente");

        InfoSerpiente &s = it_s->second;

        Posicion cabeza = s.cuerpo.front();
        Posicion cola = s.cuerpo.back();

        bool creciendo_ahora = (s.por_crecer > 0);

        if (dir == Direccion::Norte) cabeza.y++;
        else if (dir == Direccion::Sur) cabeza.y--;
        else if (dir == Direccion::Este) cabeza.x++;
        else if (dir == Direccion::Oeste) cabeza.x--;

        auto it_tab = tablero.find(cabeza);

        // Si muere, hay que eliminarla del tablero, de la lista de serpientes Y DEL RANKING
        if (it_tab != tablero.end() && it_tab->second == Elemento::Serpiente) {
            bool es_su_cola = (cabeza == cola);

            if (!(es_su_cola && !creciendo_ahora)) {
                for (auto &p : s.cuerpo) tablero.erase(p);
                
                // Borrar del ranking
                ranking.erase({nombre, s.puntuacion, s.instante_puntuacion});
                
                serpientes.erase(it_s);
                return true;
            }
        }

        if (it_tab != tablero.end() && it_tab->second == Elemento::Manzana) {
            auto it_m = manzanas.find(cabeza);
            
            // Al cambiar la puntuación, tenemos que actualizar el set del ranking.
            // En `std::set`, la forma segura es: 1. Borrar el viejo, 2. Modificar, 3. Insertar el nuevo.
            ranking.erase({nombre, s.puntuacion, s.instante_puntuacion});

            contador_tiempo++; // Avanzamos el reloj global
            s.por_crecer += it_m->second.crecimiento; 
            s.puntuacion += it_m->second.puntuacion;
            s.instante_puntuacion = contador_tiempo; // Guardamos el nuevo instante

            ranking.insert({nombre, s.puntuacion, s.instante_puntuacion});

            manzanas.erase(it_m);
            tablero.erase(cabeza); 
        }

        s.cuerpo.push_front(cabeza);
        tablero[cabeza] = Elemento::Serpiente;

        if (creciendo_ahora) {
            s.por_crecer--;
        } else {
            tablero.erase(cola);
            s.cuerpo.pop_back();
        }
        return false;
    }

    Elemento que_hay(const Posicion &p) const {
        auto it = tablero.find(p);
        if (it == tablero.end()) return Elemento::Nada;
        return it->second;
    }

    // NUEVA OPERACIÓN SOLICITADA
    vector<pair<string, int>> mejores_puntuaciones(int n) const {
        vector<pair<string, int>> res;
        int asignados = 0;
        
        // El set ya está perfectamente ordenado gracias al operador < modificado.
        // Solo tenemos que iterar y coger los primeros 'n' elementos.
        for (auto it = ranking.begin(); it != ranking.end() && asignados < n; ++it) {
            res.push_back({it->nombre, it->puntuacion});
            asignados++;
        }
        return res;
    }
};

bool tratar_caso() {
    JuegoSerpiente juego;
    string operacion;
    cin >> operacion;

    if (cin.eof()) return false;

    while (operacion != "FIN") {
        try {
            if (operacion == "nueva_serpiente") {
                string nombre;
                Posicion p;
                cin >> nombre >> p.x >> p.y;
                juego.nueva_serpiente(nombre, p);
            }
            else if (operacion == "nueva_manzana") {
                Posicion p;
                int c, punt;
                cin >> p.x >> p.y >> c >> punt;
                juego.nueva_manzana(p, c, punt);
            }
            else if (operacion == "puntuacion") {
                string nombre;
                cin >> nombre;
                cout << nombre << " tiene " << juego.puntuacion(nombre) << " puntos\n";
            }
            else if (operacion == "avanzar") {
                string nombre;
                Direccion d;
                cin >> nombre >> d;
                if (juego.avanzar(nombre, d))
                    cout << nombre << " muere\n";
            }
            else if (operacion == "que_hay") {
                Posicion p;
                cin >> p.x >> p.y;
                cout << juego.que_hay(p) << "\n";
            }
            // PROCESAR LA NUEVA OPERACIÓN EN LA ENTRADA
            else if (operacion == "mejores_puntuaciones") {
                int n;
                cin >> n;
                auto top = juego.mejores_puntuaciones(n);
                cout << "Las " << top.size() << " mejores puntuaciones:\n";
                for (const auto& par : top) {
                    cout << "  " << par.first << " (" << par.second << ")\n";
                }
            }
        }
        catch (exception &e) {
            cout << "ERROR: " << e.what() << "\n";
        }

        cin >> operacion;
    }

    cout << "---\n";
    return true;
}

int main() {
#ifndef DOMJUDGE
    std::ifstream in("sample.in");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    while (tratar_caso()) {}

#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
#endif
    return 0;
}