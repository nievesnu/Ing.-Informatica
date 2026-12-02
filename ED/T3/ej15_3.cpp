#include <iostream>
#include <algorithm>
#include "arbin.h"

template <class T>
bool esHoja(Arbin<T> a){
    if(a.esVacio()) return false;
    if (a.hijoDer().esVacio() && a.hijoIz().esVacio()) return true;
    return false;
}

double evalua(const Arbin<string> &a){
    if(a.esVacio()) return 0;
    
    if(esHoja(a)) {
        return stod(a.raiz());
    } else {
        double der = evalua(a.hijoDer());
        double izq = evalua(a.hijoIz());

        string op = a.raiz();
        if (op == "+") {
            return izq + der;
        } else if (op == "-") {
        return izq - der;
        } else if (op == "*") {
        return izq * der;
        } else if (op == "/") {
        if (der == 0) {
            throw std::domain_error("División por cero");
        }
        return izq / der;
        } else {
        throw std::invalid_argument("Operador desconocido: " + op);
        }
    }   
}

int main() {
    // (3 + (2 * 4)) → árbol: + (3, * (2, 4))
    Arbin<string> a1("3");
    Arbin<string> a2("2");
    Arbin<string> a3("4");
    Arbin<string> mult(a2, "*", a3); // (2 * 4)
    Arbin<string> suma(a1, "+", mult); // (3 + (2 * 4))
    
    cout << "Resultado de (3 + (2 * 4)): " << evalua(suma) << endl; // Debe dar 11
    
    // ((10 / 2) - 3) → árbol: - ( / (10, 2), 3 )
    Arbin<string> a4("10");
    Arbin<string> a5("2");
    Arbin<string> div(a4, "/", a5); // (10 / 2)
    Arbin<string> a6("3");
    Arbin<string> resta(div, "-", a6); // ((10 / 2) - 3)
    
    cout << "Resultado de ((10 / 2) - 3): " << evalua(resta) << endl; // Debe dar 2
    
    // (7 * (5 - 1)) → árbol: * (7, - (5, 1))
    Arbin<string> a7("7");
    Arbin<string> a8("5");
    Arbin<string> a9("1");
    Arbin<string> resta2(a8, "-", a9); // (5 - 1)
    Arbin<string> mult2(a7, "*", resta2); // (7 * (5 - 1))
    
    cout << "Resultado de (7 * (5 - 1)): " << evalua(mult2) << endl; // Debe dar 28
    
    return 0;
}