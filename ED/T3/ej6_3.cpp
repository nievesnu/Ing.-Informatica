#include <iostream>
#include "arbin.h"

bool esDegenerado(Arbin<int> a){
    if (a.esVacio()) return true;
    if (!a.hijoDer().esVacio() && !a.hijoIz().esVacio()) return false; 
    if (a.hijoDer().esVacio() || a.hijoIz().esVacio()) return true;
        
    return esDegenerado(a.hijoDer()) && esDegenerado(a.hijoIz());
}

int main() {

// Árbol vacío
Arbin<int> vacio;

// Árbol homogéneo: solo un nodo
Arbin<int> hoja(1);

// Árbol homogéneo con 3 niveles completos
Arbin<int> izq(Arbin<int>(2), 1, Arbin<int>(3));
Arbin<int> der(Arbin<int>(4), 1, Arbin<int>(5));
Arbin<int> arbol1(izq, 0, der);

// Árbol NO homogéneo: el hijo izquierdo no tiene hijo izquierdo
Arbin<int> izq2(Arbin<int>(), 2, Arbin<int>(3));
Arbin<int> der2(Arbin<int>(4), 1, Arbin<int>(5));
Arbin<int> arbol2(izq2, 0, der2);

// Pruebas
cout << "Arbol vacio: " << (esDegenerado(vacio) ? "degenerado" : "no degenerado") << endl;
cout << "Arbol hoja: " << (esDegenerado(hoja) ? "degenerado" : "no degenerado") << endl;
cout << "Arbol1: " << (esDegenerado(arbol1) ? "degenerado" : "no degenerado") << endl;
cout << "Arbol2: " << (esDegenerado(arbol2) ? "degenerado" : "no degenerado") << endl;

return 0;
}