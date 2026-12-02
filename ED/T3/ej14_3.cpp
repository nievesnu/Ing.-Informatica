//chatgpt

#include <iostream>
#include "arbin.h"
#include "lista.h" // Usaremos la lista como una cola

using namespace std;

// Función que calcula el máximo número de nodos en un mismo nivel (ancho máximo)
template <typename T>
int maxNivel(const Arbin<T>& arbol) {
    if (arbol.esVacio()) return 0;

    Lista<Arbin<T>> cola;
    cola.ponFinal(arbol);
    int maximo = 0;

    while (!cola.esVacia()) {
        int nivel = cola.longitud();
        if (nivel > maximo) maximo = nivel;

        // Procesamos los nodos de este nivel
        for (int i = 0; i < nivel; i++) {
            Arbin<T> actual = cola.primero();
            cola.quitaPrimero();

            if (!actual.hijoIz().esVacio()) cola.ponFinal(actual.hijoIz());
            if (!actual.hijoDer().esVacio()) cola.ponFinal(actual.hijoDer());
        }
    }

    return maximo;
}

// Función para construir algunos árboles de prueba
Arbin<int> creaArbolPrueba1() {
    // Árbol:      1
    //           /   \
    //          2     3
    //         /
    //        4
    Arbin<int> a4(4);
    Arbin<int> a2(a4, 2, Arbin<int>());
    Arbin<int> a3(3);
    Arbin<int> a1(a2, 1, a3);
    return a1;
}

Arbin<int> creaArbolPrueba2() {
    // Árbol:      1
    //           /   \
    //          2     3
    //         / \   / \
    //        4   5 6   7
    Arbin<int> a4(4), a5(5), a6(6), a7(7);
    Arbin<int> a2(a4, 2, a5);
    Arbin<int> a3(a6, 3, a7);
    Arbin<int> a1(a2, 1, a3);
    return a1;
}

Arbin<int> creaArbolPrueba3() {
    // Árbol vacío
    return Arbin<int>();
}

int main() {
    // Prueba 1
    Arbin<int> arbol1 = creaArbolPrueba1();
    cout << "Max nivel arbol1: " << maxNivel(arbol1) << endl; // Debe ser 2

    // Prueba 2
    Arbin<int> arbol2 = creaArbolPrueba2();
    cout << "Max nivel arbol2: " << maxNivel(arbol2) << endl; // Debe ser 4

    // Prueba 3
    Arbin<int> arbol3 = creaArbolPrueba3();
    cout << "Max nivel arbol3: " << maxNivel(arbol3) << endl; // Debe ser 0

    // Prueba 4: Árbol solo raíz
    Arbin<int> arbol4(10);
    cout << "Max nivel arbol4: " << maxNivel(arbol4) << endl; // Debe ser 1

    return 0;
}
