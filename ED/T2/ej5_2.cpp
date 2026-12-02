#include <iostream>
#include <vector>
#include <string>
#include "pila.h"  

using namespace std;

/// @brief 
/// @param pila 
/// @return 
void recursivo( Pila <int> pila){
    //Pila <int> pila;
    int num;
    if (pila.esVacia())
    {
        return;
    }else
    {
        num = pila.cima();
        pila.desapila();
        recursivo(pila);
        cout << num << " ";
    }
    
    
}

void iterativa(Pila<int> original) {
    Pila<int> auxiliar;
    while (!original.esVacia()) {
        int num = original.cima();  
        original.desapila();
        auxiliar.apila(num);
    }
    while (!auxiliar.esVacia()) {
        int num = auxiliar.cima();
        auxiliar.desapila();
        cout << num << " ";
    }
}


int main(){
    Pila <int> pila;
    pila.apila(1);
    pila.apila(2);
    pila.apila(3);
    pila.apila(4);
    pila.apila(5);
    
    int opcion;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Imprimir recursivamente.\n";
        cout << "2. Imprimir iterativamente.\n";
        cout << "3. Imprimir usando la version integrada (enlazada).\n";
        cout << "0. Salir.\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        
        switch(opcion) {
            case 1: {
                cout << "\nImpresion recursiva: ";
                // Se pasa una copia para no modificar la pila original.
                recursivo(pila);
                cout << endl;
                break;
            }
            case 2: {
                cout << "\nImpresion iterativa: ";
                iterativa(pila);
                cout << endl;
                break;
            }
            case 3: {
                cout << "\nImpresion usando la version enlazada: ";
                // Creamos una copia para llamar al método integrante del TAD.
                Pila<int> copia = pila;
                pila.imprimir();
                // El método 'imprimir()' de la clase ya añade el salto de línea.
                break;
            }
            case 0:
                cout << "\nSaliendo...\n";
                break;
            default:
                cout << "\nOpcion no valida!\n";
        }
    } while(opcion != 0);
    
    return 0;
}