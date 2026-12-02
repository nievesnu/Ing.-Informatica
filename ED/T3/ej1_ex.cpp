#include <iostream>
#include <algorithm>
#include "arbin.h"

int cauce(const Arbin<int>& a) {
    
    if (a.esVacio()) return 0;
    if (a.hijoIz().esVacio() && a.hijoDer().esVacio()) return 1;  // Es un manantial

    // Suma de los caudales de los hijos
    int caudalIzq = cauce(a.hijoIz());
    int caudalDer = cauce(a.hijoDer());
    int caudalTotal = caudalIzq + caudalDer + a.raiz(); // raíz puede ser 0 o negativa
    if (caudalTotal < 0) caudalTotal = 0;
    return caudalTotal;
}

int contarTramosNavegables(const Arbin<int>& a){
    if(a.esVacio()) return 0;
    int caudal = cauce(a); 
    int tramos = 0;
    if (caudal>=3) tramos =1;
    tramos += contarTramosNavegables(a.hijoIz());
    tramos += contarTramosNavegables(a.hijoDer());
    return tramos;
}

int main() {
    // Construcción del árbol representando la cuenca del río (según la imagen)
    Arbin<int> manantial1(1);
    Arbin<int> manantial2(1);
    Arbin<int> manantial3(1);
    Arbin<int> manantial4(1);

    Arbin<int> nodo1(manantial1, 0, manantial2);
    Arbin<int> nodo2(manantial3, 0,manantial4);

    Arbin<int> embalse(nodo1, -2,nodo2);

    Arbin<int> nodoRaiz(embalse, 0, manantial4);

    // Calcular número de tramos navegables
    int tramos = contarTramosNavegables(nodoRaiz);

    cout << "Número de tramos navegables: " << tramos << endl;

    return 0;
}
