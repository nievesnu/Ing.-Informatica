#include <iostream>
#include "arbin.h"

bool esHoja(Arbin<int> a){
    if(a.esVacio() || a.hijoDer().esVacio() && a.hijoIz().esVacio()) return true;
    return false; 
}

bool caminoRaizHoja(Arbin<int> a, int valor){
    if(a.esVacio()) return false;
    if (esHoja(a)) return valor == a.raiz();

    int suma = valor - a.raiz();
    return caminoRaizHoja(a.hijoIz(), suma) || caminoRaizHoja(a.hijoDer(), suma);
}

int numCaminos(Arbin<int> a, int valor){
    if(a.esVacio()) return 0;
    if (esHoja(a)) return (valor == a.raiz()) ? 1 : 0;
    int suma = valor - a.raiz();
    return numCaminos(a.hijoIz(), suma) || numCaminos(a.hijoDer(), suma);
}

int main() {
    // Árbol de ejemplo:
    // 5
    // /
    // 4 8
    // / /
    // 11 13 4
    // / \
    // 7 2 1
    Arbin<int> a1(
        Arbin<int>(
            Arbin<int>(
                Arbin<int>(7),
                11,
                Arbin<int>(2)
            ),
            4,
            Arbin<int>()
        ),
        5,
        Arbin<int>(
            Arbin<int>(13),
            8,
            Arbin<int>(
                Arbin<int>(),
                4,
                Arbin<int>(1)
            )
        )
    );
    
    cout << "Probando el árbol dado:" << endl;
    int suma1 = 22;
    cout << "¿Existe un camino con suma " << suma1 << "? " << (caminoRaizHoja(a1, suma1) ? "Sí" : "No") << endl;
    cout << "Número de caminos con suma " << suma1 << ": " << numCaminos(a1, suma1) << endl;
    
    // Otro caso de prueba: árbol vacío
    Arbin<int> vacio;
    cout << "Árbol vacío, suma 0: " << (caminoRaizHoja(vacio, 0) ? "Sí" : "No") << endl;
    cout << "Número de caminos con suma 0: " << numCaminos(vacio, 0) << endl;
    
    // Otro caso de prueba: árbol con un solo nodo
    Arbin<int> simple(5);
    cout << "Árbol con un solo nodo 5, suma 5: " << (caminoRaizHoja(simple, 5) ? "Sí" : "No") << endl;
    cout << "Número de caminos con suma 5: " << numCaminos(simple, 5) << endl;
    
    // Otro caso de prueba: suma que no existe
    int sumaNoExiste = 100;
    cout << "¿Existe un camino con suma " << sumaNoExiste << "? " << (caminoRaizHoja(a1, sumaNoExiste) ? "Sí" : "No") << endl;
    cout << "Número de caminos con suma " << sumaNoExiste << ": " << numCaminos(a1, sumaNoExiste) << endl;
    
    return 0;
}    