#include <iostream>
#include <algorithm>
#include "arbin.h"

int tiempoAyudaAux(const Arbin<char> &a, int profundidad){
    if (a.esVacio()){ 
        return 0;
    }else{
        int tiempo = 0;
        if (a.raiz() == 'X'){
            tiempo += 2 * profundidad;
        }
        tiempo += tiempoAyudaAux(a.hijoDer(), profundidad + 1);
        tiempo += tiempoAyudaAux(a.hijoIz(), profundidad + 1);
        return tiempo;
    }
    
}

int tiempoAyuda(const Arbin<char> &a){
    return tiempoAyudaAux(a, 0);
}

int main() {
    // Ejemplo 1: árbol vacío
    Arbin<char> vacio;
    cout << "Ejemplo 1 (árbol vacío): " << tiempoAyuda(vacio) << endl; // debe dar 0

    // Ejemplo 2: árbol sin 'X'
    Arbin<char> a2 = Arbin<char>(
        Arbin<char>('A'),
        'B',
        Arbin<char>('C')
    );
    cout << "Ejemplo 2 (sin 'X'): " << tiempoAyuda(a2) << endl; // debe dar 0

    // Ejemplo 3: árbol con una 'X' en raíz
    Arbin<char> a3('X');
    cout << "Ejemplo 3 ('X' en raíz): " << tiempoAyuda(a3) << endl; // debe dar 0

    // Ejemplo 4: árbol con varias 'X'
    Arbin<char> a4 = Arbin<char>(
        Arbin<char>(
            Arbin<char>('X'),
            'A',
            Arbin<char>()
        ),
        'B',
        Arbin<char>(
            Arbin<char>('C'),
            'X',
            Arbin<char>('X')
        )
    );
    cout << "Ejemplo 4 (varias 'X'): " << tiempoAyuda(a4) << endl;
    // debe dar: (izq->X a profundidad 2) 4 + (der->X en profundidad 2) 4 + (der->X en profundidad 3) 6 = 14

    return 0;
}