#include <iostream>
#include <algorithm>
#include "arbin.h"

int talla(const Arbin<int>& a) {
    if (a.esVacio()) return 0;
    return 1 + max(talla(a.hijoIz()), talla(a.hijoDer()));
}

bool esBalanceadoAux(Arbin<int> a, int altura){
    if(a.esVacio()){
        altura = 0;
        return true;
    }
    int alturaIz = 0;
    int alturaDer = 0;

    bool izq = esBalanceadoAux(a.hijoIz(), alturaIz);
    bool der = esBalanceadoAux(a.hijoDer(), alturaDer);

    altura = (alturaIz > alturaDer ? alturaIz : alturaDer) + 1;

    if (!izq || !der)
    {
        return false;
    }
    int diferencia = alturaIz - alturaDer;
    if (diferencia < 0) diferencia = -diferencia;

    return diferencia <= 1;
    
}

bool esBalanceado(Arbin<int> a){
    int altura = 0;
    return esBalanceadoAux(a, altura);
}

/*bool esBalanceado(Arbin<int> a){
    if (talla(a.hijoDer()) - talla(a.hijoIz()) == 1 || 
    talla(a.hijoDer()) - talla(a.hijoIz()) == 0  || 
    talla(a.hijoDer()) - talla(a.hijoIz()) == -1){
        if (esBalanceado(a.hijoDer()) && esBalanceado(a.hijoIz())){
            return true;
        }
    }
     
    return false;
}*/

int main() {
    // Árbol vacío
    Arbin<int> vacio;
    cout << "Arbol vacio balanceado? " << (esBalanceado(vacio) ? "Sí" : "No") << endl;

    // Árbol con un solo nodo
    Arbin<int> simple(5);
    cout << "Arbol simple balanceado? " << (esBalanceado(simple) ? "Sí" : "No") << endl;

    // Árbol completamente balanceado
    Arbin<int> izq(Arbin<int>(2), 1, Arbin<int>(3));
    Arbin<int> der(Arbin<int>(6), 5, Arbin<int>(7));
    Arbin<int> raiz(izq, 4, der);
    cout << "Arbol balanceado completo? " << (esBalanceado(raiz) ? "Sí" : "No") << endl;

    // Árbol desbalanceado
    Arbin<int> desb(Arbin<int>(Arbin<int>(Arbin<int>(1), 2, Arbin<int>()), 3, Arbin<int>()), 4, Arbin<int>());
    cout << "Arbol desbalanceado? " << (esBalanceado(desb) ? "Sí" : "No") << endl;

    return 0;
}
