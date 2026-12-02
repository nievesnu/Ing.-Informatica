#include <iostream>
#include <vector>
#include <algorithm>

#include "ej1_3.h"

using namespace std;

bool esIgual(Arbin <int> a1, Arbin <int> a2){
    return a1.esVacio() && a2.esVacio() ||
    a1.raiz() == a2.raiz() && 
    esIgual(a1.hijoDer(), a2.hijoDer()) && 
    esIgual(a1.hijoIz(), a2.hijoIz()); 
}

int numNodos(Arbin <int> a){
    if (a.esVacio()) return 0;
    return 1 + numNodos(a.hijoDer()) + numNodos(a.hijoIz()); 
}

bool esHoja(Arbin <int> a){
    if (a.esVacio()) return false;
    return a.hijoDer().esVacio() && a.hijoIz().esVacio();
}

int numHojas(Arbin <int> a){
    if (a.esVacio()) return 0;
    if (esHoja(a)) return 1;
    return numHojas(a.hijoDer()) + numHojas(a.hijoIz());
}

template <typename T>
int talla(const Arbin<T>& a) {
    if (a.esVacio()) return 0;
    return 1 + max(talla(a.hijoIz()), talla(a.hijoDer()));
}


template <typename T>
Arbin<T> espejo(const Arbin <T> a){
    if (a.esVacio()) return Arbin<T>();
    return Arbin<T>(espejo(a.hijoDer()), a.raiz(), espejo(a.hijoIz()));

}

int minElem(Arbin <int> a){
    if (a.esVacio()) return 0;
    int minimo = a.raiz();
    if (!a.hijoIz().esVacio())
        minimo = min(minimo, minElem(a.hijoIz()));
    if (!a.hijoDer().esVacio())
        minimo = min(minimo, minElem(a.hijoDer()));
    return minimo;
}

template <class T>
Lista<T> preorden(const Arbin<T>&a){
    Lista<T> resul;
    preordenAux(a, resul);
    return resul;
}

template <class T>
Lista<T> postorden(const Arbin<T>&a){
    Lista<T> resul;
    postordenAux(a, resul);
    return resul;
}

template <class T>
Lista<T> inorden(const Arbin<T>&a){
    Lista<T> resul;
    inordenAux(a, resul);
    return resul;
}

template <class T>
void preordenAux(const Arbin<T>&a, Lista<T>& resul){
    if (!a.esVacio())
    {
        resul.pon_final(a.raiz());
        preordenAux(a.hijoIz(), resul);
        preordenAux(a.hijoDer(), resul);
    }
    
}
template <class T>
void postordenAux(const Arbin<T>&a, Lista<T>& resul){
    if (!a.esVacio())
    {
        postordenAux(a.hijoIz(), resul);
        postordenAux(a.hijoDer(), resul);
        resul.pon_final(a.raiz());
    }
    
}
template <class T>
void inordenAux(const Arbin<T>&a, Lista<T>& resul){
    if (!a.esVacio())
    {
        inordenAux(a.hijoIz(), resul);
        resul.pon_final(a.raiz());
        inordenAux(a.hijoDer(), resul);
    }
    
}

int main() {
    Arbin<int> a1(Arbin<int>(Arbin<int>(1), 3, Arbin<int>()),
                   5,
                   Arbin<int>(Arbin<int>(7), 8, Arbin<int>(9)));

    cout << "Árbol construido." << endl;

    // 1. numNodos
    cout << "Número de nodos: " << numNodos(a1) << endl;

    // 2. esHoja
    cout << "El nodo raíz es hoja? " << (esHoja(a1) ? "Sí" : "No") << endl;
    cout << "El hijo izquierdo de la raíz es hoja? " << (esHoja(a1.hijoIz()) ? "Sí" : "No") << endl;

    // 3. numHojas
    cout << "Número de hojas: " << numHojas(a1) << endl;

    // 4. talla
    cout << "Talla del árbol: " << talla(a1) << endl;

    // 5. espejo
    Arbin<int> espejoArbol = espejo(a1);
    cout << "Raíz del árbol espejo: " << espejoArbol.raiz() << endl;
    cout << "Raíz del hijo izquierdo del árbol espejo: " << espejoArbol.hijoIz().raiz() << endl;
    cout << "Raíz del hijo derecho del árbol espejo: " << espejoArbol.hijoDer().raiz() << endl;
    cout << "Raíz del árbol: " << a1.raiz() << endl;
    cout << "Raíz del hijo izquierdo del árbol espejo: " << a1.hijoIz().raiz() << endl;
    cout << "Raíz del hijo derecho del árbol espejo: " << a1.hijoDer().raiz() << endl;


    // 6. minElem
    cout << "Mínimo elemento del árbol: " << minElem(a1) << endl;

    return 0;
}