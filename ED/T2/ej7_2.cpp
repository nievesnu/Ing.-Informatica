#include <iostream>
#include <vector>
#include "pila.h"  

using namespace std;

void programa(Pila <int>& pila, int num){

    vector<int> aux(num);

    if (num == 0 || pila.esVacia())
    {
        return;
    }

    if (num > pila.numElems()) {
        cout << "Error: La pila no tiene " << num << " elementos." << endl;
        return;
    }

    for (int i = 0; i < num; i++)
    {
        aux[i] = pila.cima();
        pila.desapila();
    }
    for (int i = 0; i < num; i++)
    {
        pila.apila(aux[i]);
    }    
}

int main(){
    Pila<int> pila;
    int cantidad;
    
    // Solicitar al usuario el número de elementos
    cout << "Ingrese el número de elementos de la pila: ";
    cin >> cantidad;
    
    // Solicitar al usuario los elementos de la pila
    // Nota: Si el usuario ingresa los elementos en el orden en que se ingresa,
    // el primer elemento ingresado quedará en la base y el último será la cima.
    int valor;
    cout << "Ingrese los " << cantidad << " elementos (separados por espacios o en líneas distintas):" << endl;
    for (int i = 0; i < cantidad; i++) {
        cin >> valor;
        pila.apila(valor);
    }
    
    int n;
    cout << "Ingrese el número de elementos a invertir (desde la cima): ";
    cin >> n;
    
    // Invertir los n elementos superiores
    programa(pila, n);
    
    // Imprimir la pila usando el método integrado (imprimir() debería mostrar de la base a la cima)
    cout << "Pila después de invertir los " << n << " elementos superiores: ";
    pila.imprimir();
    cout << endl;
    
    return 0;
}