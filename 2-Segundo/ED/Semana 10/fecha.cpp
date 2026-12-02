#include <functional>  // Incluye std::hash
#include <iostream>

using namespace std;

struct Fecha {
public:
    Fecha(int dia, int mes, int anyo): dia(dia), mes(mes), anyo(anyo) { }

    // La clase hash definida abajo es amiga de Fecha
    friend class std::hash<Fecha>;
private:
    int dia;
    int mes;
    int anyo;
};

template<>
class std::hash<Fecha> {
public:
    // Implementa aquí la sobrecarga del operador () para que
    // reciba una fecha y devuelva su código hash, que va a ser un número
    // de 8 cifras: AAAAMMDD, donde AAAA representa el año, MM
    // representa el mes, y DD representa el día del mes.

    // Ten en cuenta que esta clase está declarada como amiga de la clase Fecha,
    // por lo que puedes acceder a los atributos privados de esta última.

    size_t operator()(const Fecha& f) const {
        return f.anyo * 10000 + f.mes * 100 + f.dia;
    }
    
};

int main() {
    hash<Fecha> h;

    // Aparecen errores de compilación en las siguientes líneas. Cuando definas el
    // operador () en la clase `hash<Fecha>` estos errores desaparecerán.
    cout << "h(28/08/1983) = " << h({28, 8, 1983}) << endl;
    cout << "h(15/3/1979) = " << h({15, 3, 1979}) << endl;
    cout << "h(4/4/1978) = " << h({4, 4, 1978}) << endl;
    
    return 0;
}
