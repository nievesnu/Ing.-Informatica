//corchetes equilibrados {}
#include <iostream>
#include <vector>
#include "pila.h"  

using namespace std;

bool llavesEquilibradas(const string& codigo){
    Pila<int> pila;
    for (char c:codigo)
    {
        if (c == '{')
        {
            pila.apila(c);
        } else if (c == '}') {
            if (pila.esVacia()) {
                return false;  //llave cerrada sin abrir
            }
            pila.desapila();
        }
    }

    return pila.esVacia();
}

int main() {
    string codigo;
    cout << "Introduce el código a verificar (termina con # en una línea nueva):" << endl;

    string linea;
    while (getline(cin, linea)) {
        if (linea == "#") break;
        codigo += linea;
    }

    if (llavesEquilibradas(codigo)) {
        cout << "Las llaves están equilibradas." << endl;
    } else {
        cout << "Las llaves NO están equilibradas." << endl;
    }

    return 0;
}