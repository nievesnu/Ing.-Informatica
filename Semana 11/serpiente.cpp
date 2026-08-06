// El juego de la serpiente (1ª parte)
// -----------------------------------
// Estructuras de datos

// Añade los #include que creas necesarios
#include <iostream>
#include <fstream>
#include <cassert>
#include <queue>
#include <unordered_map>
#include <map>
#include <set>
#include <list>

using namespace std;

// Tipo para representar una posición en la cuadrícula mediante un par de
// coordenadas
struct Posicion {
    int x, y;
    Posicion(): Posicion(0,0) {}
    Posicion(int x, int y): x(x), y(y) {}

    bool operator==(const Posicion &other) const {
        return x == other.x && y == other.y;
    }
};

struct InfoSerpiente {
    string nombre;
    list<Posicion> cuerpo;
    int puntuacion = 0;
    int por_crecer = 0; // movimientos futuros en los que no se mueve la cola //lo q le falta por crecer
};

struct InfoManzana {
    int crecimiento;
    int puntuacion;
};

// Definimos una función hash para el tipo Posicion.
template<>
class std::hash<Posicion> {
public:
    int operator()(const Posicion &p) const {
        return p.x ^ (p.y << 1);
    }
};

// Tipo de datos enumerado para representar direcciones
enum class Direccion { Norte, Sur, Este, Oeste };

// Sobrecargamos el operador >> para poder leer direcciones más fácilmente.
// Bastará con hacer `cin >> d` donde `d` es una variable de tipo Direccion.
istream &operator>>(istream &in, Direccion &d) {
    string s; in >> s;
    if (s == "N") d = Direccion::Norte;
    else if (s == "S") d = Direccion::Sur;
    else if (s == "E") d = Direccion::Este;
    else if (s == "O") d = Direccion::Oeste;
    return in;
}

// Tipo de datos enumerado para representar elementos del tablero
enum class Elemento { Manzana, Serpiente, Nada };

// Sobrecargamos el operador << para poder escribir elementos del tablero más
// fácilmente. Bastará con hacer `cout << e` donde `e` es una variable de
// tipo Elemento.
ostream &operator<<(ostream &out, const Elemento &e) {
    switch (e) {
        case Elemento::Manzana: out << "MANZANA"; break;
        case Elemento::Serpiente: out << "SERPIENTE"; break;
        case Elemento::Nada: out << "NADA"; break;
    }
    return out;
}

// TAD para el juego de la serpiente. Implementa cada una de las operaciones,
// y justifica su coste.
class JuegoSerpiente {
public:
//constructora coste o(1)
    JuegoSerpiente() {}

    //coste: o(1) es una busqueda en un unordered map y asignacion de valores que son operaciones constantes
    void nueva_serpiente(const string &nombre, const Posicion &posicion) {
        if (serpientes.count(nombre)) throw domain_error("Serpiente ya existente");
        if (tablero.count(posicion)) throw domain_error("Posicion ocupada");

        InfoSerpiente s;
        s.nombre = nombre;
        s.cuerpo.push_back(posicion);

        serpientes[nombre] = s;
        tablero[posicion] = Elemento::Serpiente;
    }

    //coste: o(1) es una busqueda en un unordered map y asignacion de valores que son operaciones constantes
    void nueva_manzana(const Posicion &posicion, int crecimiento, int puntuacion) {
        if (tablero.count(posicion)) throw domain_error("Posicion ocupada");

        InfoManzana m{crecimiento, puntuacion};
        manzanas[posicion] = m;
        tablero[posicion] = Elemento::Manzana;
    }

    //coste: o(1) es una busqueda en un unordered map y asignacion de valores que son operaciones constantes
    int puntuacion(const string &nombre) const {
        auto it = serpientes.find(nombre);
        if (it == serpientes.end()) throw domain_error("Serpiente no existente");
        return it->second.puntuacion;
    }

    // Coste: O(1) avance normal pero si la serpiente muere coste O(N) siendo n la longitud de la serpiente pq tiene q buscarla y el bucle recorre toda la long
    bool avanzar(const string &nombre, const Direccion &dir) {
        auto it_s = serpientes.find(nombre);
        if (it_s == serpientes.end()) throw domain_error("Serpiente no existente");

        InfoSerpiente &s = it_s->second;

        Posicion cabeza = s.cuerpo.front();
        if (dir == Direccion::Norte) cabeza.y++;
        else if (dir == Direccion::Sur) cabeza.y--;
        else if (dir == Direccion::Este) cabeza.x++;
        else if (dir == Direccion::Oeste) cabeza.x--;

        bool crece = (s.por_crecer > 0);
        Posicion cola_eliminada;
        bool cola_guardada = false;

        if (!crece) {//si NO crece, la cola se muev
            cola_eliminada = s.cuerpo.back();
            s.cuerpo.pop_back();
            tablero.erase(cola_eliminada);
            cola_guardada = true;
        } else { //restamos 1 al crecimiento futuro
            s.por_crecer--;
        }

        auto it_tab = tablero.find(cabeza);
        if (it_tab != tablero.end() && it_tab->second == Elemento::Serpiente) {
            for (auto &p : s.cuerpo) {
                tablero.erase(p);
            }
            serpientes.erase(it_s);
            return true; // Murió
        }

        if (it_tab != tablero.end() && it_tab->second == Elemento::Manzana) {
            auto it_m = manzanas.find(cabeza);
            s.por_crecer += it_m->second.crecimiento; 
            s.puntuacion += it_m->second.puntuacion;
            manzanas.erase(it_m);
            tablero.erase(cabeza); 
        }

        s.cuerpo.push_front(cabeza);
        tablero[cabeza] = Elemento::Serpiente;

        return false;
    }

    //coste: o(1) es una busqueda en un unordered map y asignacion de valores quson operaciones constantes
    Elemento que_hay(const Posicion &p) const {
        auto it = tablero.find(p);
        if (it == tablero.end()) return Elemento::Nada;
        return it->second;
    }

private:
    // Añade los atributos y funciones privadas que veas necesarias.
    unordered_map<Posicion, Elemento> tablero;
    unordered_map<string, InfoSerpiente> serpientes;
    unordered_map<Posicion, InfoManzana> manzanas;
};

// Función para tratar un caso de prueba. Devuelve false si, en lugar de un
// caso de prueba, se ha encontrado con la marca de fin de entrada
// (EOF). Devuelve true en caso contrario.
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
    // Si estás ejecutando el programa en tu ordenador, las siguientes líneas
    // redirigiran cualquier lectura de cin al fichero 'sample.in'. Esto es
    // útil para no tener que teclear los casos de prueba por teclado cada vez
    // que ejecutas el programa.
    //
    // Si prefieres teclear los casos de prueba por teclado en tu ordenador,
    // comenta las líneas comprendidas entre los #ifndef y #endif
#ifndef DOMJUDGE
    std::ifstream in("sample.in");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    // Llamamos a `tratar_caso` hasta que se agoten los casos de prueba
    while (tratar_caso()) {}

    // Comenta esto también si has comentado lo anterior.
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
#endif
    return 0;
}