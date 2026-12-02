#include <iostream>
#include <algorithm>
#include "arbin.h"

Arbin<int> mezcla(const Arbin<int> &a1, const Arbin<int> &a2) {
    if (a1.esVacio() && a2.esVacio()) return Arbin<int>();
    if (a1.esVacio()) return a2;
    if (a2.esVacio()) return a1;

    int nuevo = a1.raiz() + a2.raiz();
    Arbin<int> izq = mezcla(a1.hijoIz(), a2.hijoIz());
    Arbin<int> der = mezcla(a1.hijoDer(), a2.hijoDer());
    return Arbin<int>(izq, nuevo, der);
}

void inorden(const Arbin<int> &a) {
    if (!a.esVacio()) {
        inorden(a.hijoIz());
        cout << a.raiz() << " ";
        inorden(a.hijoDer());
    }
}

int main() {
    // Árbol 1:       1
    //               / \
    //              2   3
    //             /
    //            4
    Arbin<int> a1(Arbin<int>(Arbin<int>(4), 2, Arbin<int>()), 1, Arbin<int>(3));

    // Árbol 2:       5
    //                 \
    //                  6
    //                   \
    //                    7
    Arbin<int> a2(Arbin<int>(), 5, Arbin<int>(Arbin<int>(), 6, Arbin<int>(7)));

    cout << "Arbol 1 (inorden): ";
    inorden(a1);
    cout << endl;

    cout << "Arbol 2 (inorden): ";
    inorden(a2);
    cout << endl;

    // Mezclar los árboles
    Arbin<int> mezclaRes = mezcla(a1, a2);

    cout << "Arbol mezcla (inorden): ";
    inorden(mezclaRes);
    cout << endl;

    // Otro caso de prueba: mezclar dos árboles vacíos
    Arbin<int> vacio;
    Arbin<int> mezclaVacios = mezcla(vacio, vacio);
    cout << "Mezcla de dos arboles vacíos: ";
    inorden(mezclaVacios);
    cout << endl;

    // Otro caso de prueba: mezclar árbol no vacío con vacío
    Arbin<int> mezclaVacioNoVacio = mezcla(a1, vacio);
    cout << "Mezcla de árbol no vacío y vacío: ";
    inorden(mezclaVacioNoVacio);
    cout << endl;

    return 0;
}