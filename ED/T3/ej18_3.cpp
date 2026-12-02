#include <iostream>
#include <algorithm>
#include "arbin.h"

int altura(Arbin<int> a){
    if (a.esVacio()) return 0;
    int alturaIz = altura(a.hijoIz());
    int alturaDer = altura(a.hijoDer());
    return 1 + (alturaIz > alturaDer ? alturaIz : alturaDer);
}

bool esHoja(Arbin<int> a){
    if (a.esVacio()) return false;
    if (a.hijoDer().esVacio() && a.hijoIz().esVacio()) return true;
    return false;
}

bool esSemicompletoAux(const Arbin<int> &a, int nivel, int alturaTotal, bool &penultimoVistoHoja){
    if (a.esVacio()) return true;
    
    if (nivel < alturaTotal -2) //nivel anteriores al penultimo
    {
        if (a.hijoDer().esVacio() || a.hijoIz().esVacio())return false;
        return esSemicompletoAux(a.hijoIz(), nivel + 1, alturaTotal, penultimoVistoHoja)
        && esSemicompletoAux(a.hijoDer(), nivel + 1, alturaTotal, penultimoVistoHoja);
    }else if (nivel == alturaTotal -2) //penultimo nivel 
    {
        if(esHoja(a)){
            penultimoVistoHoja = true;
            return true;
        }else if (!a.hijoIz().esVacio() && !a.hijoDer().esVacio()) {
            // Los hijos deben ser hojas
            if (!a.hijoIz().hijoIz().esVacio() || !a.hijoIz().hijoDer().esVacio()) return false;
            if (!a.hijoDer().hijoIz().esVacio() || !a.hijoDer().hijoDer().esVacio()) return false;
            if (penultimoVistoHoja) return false; // primero nodos con 2 hijos hoja, luego nodos hoja
            return true;
        } else {
            return false; // no puede tener solo un hijo
        }
        
    }else{
        if (!esHoja(a)) return false;      
    }
    return false;
}

bool esSemicompleto(const Arbin<int> &a){
    int h = altura(a);
    bool penultimoVistoHoja = false;
    return esSemicompletoAux(a, 0, h, penultimoVistoHoja);
}

bool esCompletoAux(const Arbin<int> &a, int nivel, int altura){
    if (a.esVacio()) return true;
    if (nivel == altura -1)
    {
        if (esHoja(a) || !a.hijoDer().esVacio() && !a.hijoIz().esVacio()) return true;
    }else {
        if (a.hijoIz().esVacio() || a.hijoDer().esVacio()) return false;
        return esCompletoAux(a.hijoIz(), nivel + 1, altura)
            && esCompletoAux(a.hijoDer(), nivel + 1, altura);
    }
    return false;
}

bool esCompleto(const Arbin<int> &a){
    int h = altura(a);
    return esCompletoAux(a, 0, h);
}

int main() {
    // Ejemplo 1: Árbol vacío
    Arbin<int> aVacio;
    cout << "Arbol vacio: " << endl;
    cout << "Semi-completo: " << (esSemicompleto(aVacio) ? "SI" : "NO") << endl;
    cout << "Completo: " << (esCompleto(aVacio) ? "SI" : "NO") << endl << endl;

    // Ejemplo 2: Árbol completo
    Arbin<int> hoja1(1);
    Arbin<int> hoja2(2);
    Arbin<int> hoja3(3);
    Arbin<int> hoja4(4);
    Arbin<int> izq(hoja1, 5, hoja2);
    Arbin<int> der(hoja3, 6, hoja4);
    Arbin<int> completo(izq, 7, der);
    cout << "Arbol completo: " << endl;
    cout << "Semi-completo: " << (esSemicompleto(completo) ? "SI" : "NO") << endl;
    cout << "Completo: " << (esCompleto(completo) ? "SI" : "NO") << endl << endl;

    // Ejemplo 3: Árbol semi-completo pero no completo
    Arbin<int> hoja5(8);
    Arbin<int> semiIzq(hoja1, 9, hoja2);
    Arbin<int> semiDer(hoja3, 10, hoja4);
    Arbin<int> semiCompleto(semiIzq, 11, hoja5); // penúltimo nivel: primero nodos con 2 hijos hoja, luego hoja
    cout << "Arbol semi-completo pero no completo: " << endl;
    cout << "Semi-completo: " << (esSemicompleto(semiCompleto) ? "SI" : "NO") << endl;
    cout << "Completo: " << (esCompleto(semiCompleto) ? "SI" : "NO") << endl << endl;

    // Ejemplo 4: Árbol no semi-completo ni completo
    Arbin<int> hoja6(12);
    Arbin<int> malIzq(hoja1, 13, hoja2);
    Arbin<int> malDer(hoja3, 14, hoja6);
    Arbin<int> noSemi(malIzq, 15, malDer); // penúltimo nivel mal: nodo hoja antes de nodos con 2 hijos hoja
    cout << "Arbol no semi-completo ni completo: " << endl;
    cout << "Semi-completo: " << (esSemicompleto(noSemi) ? "SI" : "NO") << endl;
    cout << "Completo: " << (esCompleto(noSemi) ? "SI" : "NO") << endl;

    return 0;
}