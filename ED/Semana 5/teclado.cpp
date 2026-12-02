// Teclado estropeado
// ------------------
// Estructuras de datos


#include <iostream>
#include <cassert>
#include <list>

using namespace std;


bool tratar_caso() {
  // Escribe aquí el código para leer y tratar un caso de prueba.
  // La función debe devolver false si no se puede leer ningún caso de prueba
  // porque se ha llegado al fin de la entrada, o true en caso contrario.

    string linea;
    if (!getline(cin, linea)) return false;
    char c;
    list<char> texto;
    auto it = texto.begin();

    for (char c : linea) {

        if (c == '-') {
            it = texto.begin();
        }

        else if (c == '+') {
            it = texto.end();
        }

        else if (c == '*') {
            if (it != texto.end()) {
                ++it;
            }
        }

        else if (c == '3') {
            if (it != texto.end()) {
                it = texto.erase(it);
            }
        }

        else {
            it = texto.insert(it, c);
            ++it;
        }
    }

    for (char c : texto) {
        cout << c;
    }
    cout << endl;

    return true;
}

int main() {
  // Ejecutamos tratar_caso() hasta que nos devuelva `false`
  while (tratar_caso()) { }
  return 0;
}
