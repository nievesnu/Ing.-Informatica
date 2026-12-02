//ej 2 mas () []

#include <iostream>
#include <vector>
#include "pila.h"  

using namespace std;

bool llavesEquilibradas(const string& codigo){
    Pila<int> pila;
    for (char c:codigo)
    {
        if (c == '(' || c == '{' || c == '[') {
            pila.apila(c);
        } else if (c == ')' || c == '}' || c == ']') {
            if (pila.esVacia()) return false; // Cerrando sin abrir

            char tope = pila.cima();
            pila.desapila();

            // Verifica correspondencia
            if ((c == ')' && tope != '(') ||
                (c == '}' && tope != '{') ||
                (c == ']' && tope != '[')) {
                return false;  // Desbalanceado
            }
        }
    }

    return pila.esVacia();
}

int main() {
    string linea, entrada;
    cout << "Introduce la cadena a verificar (termina con # en una línea nueva):\n";
    while (getline(cin, linea)) {
        if (linea == "#") break;
        entrada += linea;
    }

    if (llavesEquilibradas(entrada)) {
        cout << "La secuencia está EQUILIBRADA." << endl;
    } else {
        cout << "La secuencia NO está equilibrada." << endl;
    }

    return 0;
}