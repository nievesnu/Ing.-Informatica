//Implementa, con ayuda de una pila, un procedimiento no recursivo que reciba
//como parámetro un número entero n >= 0 y escriba por pantalla sus dígitos en
//orden lexicográfico y su suma. Por ejemplo, ante n = 64323 escribirá:
//6 + 4 + 3 + 2 + 3 = 18

#include <iostream>
#include <vector>
#include "pila.h"  

using namespace std;

void procedimiento(int n){
    
    if (n == 0)
    {
        cout << "0 = 0" << endl;
        return;
    }
    
    Pila<int> pila;

    while (n>0)
    {
        int digito = n%10;
        pila.apila(digito);
        n/=10;
    }

    vector<int> digitos;
    while (!pila.esVacia()) {
        digitos.push_back(pila.cima());
        pila.desapila();
    }
    int suma = 0;
    for (size_t i = 0; i < digitos.size(); ++i) {
        cout << digitos[i];
        suma += digitos[i];
        if (i < digitos.size() - 1)
            cout << " + ";
    }

    cout << " = " << suma << endl;
    
}

int main() {
    int numero;
    cout << "Introduce un número entero mayor o igual que 0: ";
    cin >> numero;

    if (numero < 0) {
        cout << "El número debe ser mayor o igual a 0." << endl;
    } else {
        procedimiento(numero);
    }

    return 0;
}