//fibonacci

#include <iostream>
#include <string>
#include <algorithm>
#include "arbin.h"

using namespace std;

Arbin<int> fibonacci(int n){
    
    if (n == 0 || n == 1) return Arbin<int>(n);
    if (n>1)
    {
        Arbin<int> izq = fibonacci(n-1);
        Arbin<int> der = fibonacci(n-2);
        return Arbin<int>(izq, izq.raiz() + der.raiz(), der);
    }
}

Arbin<int> arbolFibonacciIterativo(int n) {
    if (n == 0) {
        return Arbin<int>(0);
    } else if (n == 1) {
        return Arbin<int>(1);
    } else {
        Arbin<int> a = Arbin<int>(0); // F0
        Arbin<int> b = Arbin<int>(1); // F1
        Arbin<int> c;

        for (int i = 2; i <= n; i++) {
            c = Arbin<int>(b, a.raiz() + b.raiz(), a);
            a = b;
            b = c;
        }
        return b;
    }
}

void inorden(const Arbin<int>& a) {
    if (!a.esVacio()) {
        inorden(a.hijoIz());
        cout << a.raiz() << " ";
        inorden(a.hijoDer());
    }
}

int main() {
    int n;
    cout << "Introduce n para el árbol de Fibonacci: ";
    cin >> n;

    // 1️⃣ Recursivo básico
    Arbin<int> arbolRec = fibonacci(n);
    cout << "Inorden (Recursivo básico): ";
    inorden(arbolRec);
    cout << "\nRaiz: " << arbolRec.raiz() << endl;


    // 3️⃣ Iterativo
    Arbin<int> arbolIter = arbolFibonacciIterativo(n);
    cout << "Inorden (Iterativo): ";
    inorden(arbolIter);
    cout << "\nRaiz: " << arbolIter.raiz() << endl;

    return 0;
}