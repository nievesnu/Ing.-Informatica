#include <iostream>
#include <fstream>
#include <cassert>
#include <cmath>

using namespace std;

struct Nodo {
    int dato;
    Nodo* sig;
};

void insertarInicio(Nodo*& cabeza, int valor) {
    Nodo* nuevo = new Nodo;

    nuevo->dato = valor;
    nuevo->sig = cabeza;

    cabeza = nuevo;
} 

void mostrar(Nodo* cabeza) {
    Nodo* aux = cabeza;

    while(aux != nullptr) {
        cout << aux->dato << " ";
        aux = aux->sig;
    }
}

void borrarInicio(Nodo*& cabeza) {
    if(cabeza == nullptr)
        return;

    Nodo* aux = cabeza;

    cabeza = cabeza->sig;

    delete aux;
}