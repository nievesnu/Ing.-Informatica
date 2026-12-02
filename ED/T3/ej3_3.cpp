#include <iostream>
#include <string>
#include "arbin.h"

using namespace std;

void printArbolAux(const Arbin<int> &arbol, const string &nivel) {
    if (arbol.esVacio()) {
        cout << nivel << "<vacio>" << endl;
    } else if (arbol.hijoIz().esVacio() && arbol.hijoDer().esVacio()) {
        // Nodo hoja
        cout << nivel << arbol.raiz() << endl;
    } else {
        // Nodo interno
        cout << nivel << arbol.raiz() << endl;
        printArbolAux(arbol.hijoIz(), nivel + "...");
        printArbolAux(arbol.hijoDer(), nivel + "...");
    }
}

void printArbol(const Arbin<int> &arbol) {
    printArbolAux(arbol, "");
}

int main() {
    Arbin<int> arbol(
        Arbin<int>(Arbin<int>(), 3, Arbin<int>()),
        5,
        Arbin<int>(Arbin<int>(), 6, Arbin<int>(Arbin<int>(), 7, Arbin<int>()))
    );

    printArbol(arbol);
    return 0;
}