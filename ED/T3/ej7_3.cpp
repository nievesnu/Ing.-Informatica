#include <iostream>
#include "arbin.h"

bool esOrdenado(Arbin<int> a, int& minimo, int& maximo){
    if(a.esVacio()) return true;
    int minIzq, maxIzq, minDer, maxDer;

    bool izqOrdenado = esOrdenado(a.hijoIz(), minIzq, maxIzq);
    bool derOrdenado = esOrdenado(a.hijoDer(), minDer, maxDer);

    bool izq = a.hijoIz().esVacio() || (maxIzq < a.raiz());
    bool der = a.hijoDer().esVacio() || (minDer > a.raiz());

    minimo = a.hijoIz().esVacio() ? a.raiz() : minIzq;
    maximo = a.hijoDer().esVacio() ? a.raiz() : maxDer;

    return izqOrdenado && derOrdenado && izq && der;

}

/*bool esOrdenado(Arbin<int> a){
    int minimo, maximo;
    return esOrdenadoAux(a, minimo, maximo);
}*/

/* Esto esta muy guay pero no es lineal O(n) sino que es O(n^2) porque recorre el arbol cada vez q hace llamada a max y min
int maximo(Arbin<int> a){
    if(a.esVacio()) return 0;
    return max(a.raiz(), max(maximo(a.hijoIz()), maximo(a.hijoDer())));
}

int minimo(Arbin<int> a){
    if(a.esVacio()) return 0;
    return min(a.raiz(), min(minimo(a.hijoIz()), minimo(a.hijoDer())));
}

bool esOrdenado(Arbin<int> a){
    if(a.esVacio()) return true;
    if (a.hijoIz().esVacio() || maximo(a.hijoIz()) < a.raiz()) {
        if(a.hijoDer().esVacio() || minimo(a.hijoDer()) > a.raiz()) {
            return esOrdenado(a.hijoIz()) && esOrdenado(a.hijoDer());
        }
    }
    return false;
}*/

int main() {

    int minimo, maximo;
    // Árbol vacío
    Arbin<int> vacio;
    cout << "Arbol vacío es ordenado? " << (esOrdenado(vacio, minimo, maximo) ? "SI" : "NO") << endl;

    // Árbol simple con un solo nodo
    Arbin<int> simple(10);
    cout << "Arbol con solo un nodo es ordenado? " << (esOrdenado(simple, minimo, maximo) ? "SI" : "NO") << endl;

    // Árbol ordenado:
    //     10
    //    /  \
    //   5    15
    Arbin<int> a1(Arbin<int>(5), 10, Arbin<int>(15));
    cout << "Arbol 10 con hijos 5 y 15 es ordenado? " << (esOrdenado(a1, minimo, maximo) ? "SI" : "NO") << endl;

    // Árbol NO ordenado:
    //     10
    //    /  \
    //   20   5
    Arbin<int> a2(Arbin<int>(20), 10, Arbin<int>(5));
    cout << "Arbol 10 con hijos 20 y 5 es ordenado? " << (esOrdenado(a2, minimo, maximo) ? "SI" : "NO") << endl;

    // Árbol ordenado más complejo:
    //       10
    //      /   \
    //     5     15
    //    / \      \
    //   2   8      20
    Arbin<int> izq(Arbin<int>(2), 5, Arbin<int>(8));
    Arbin<int> der(Arbin<int>(), 15, Arbin<int>(20));
    Arbin<int> a3(izq, 10, der);
    cout << "Arbol complejo es ordenado? " << (esOrdenado(a3, minimo, maximo) ? "SI" : "NO") << endl;

    return 0;
}