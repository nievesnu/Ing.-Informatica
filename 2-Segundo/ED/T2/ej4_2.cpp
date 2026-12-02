#include <iostream>
#include <string>
#include <cstdlib>
#include "pila.h"  

using namespace std;

int evaluarPosfija(const string& expr) {
    Pila<int> pila;

    for (char c : expr) {
        if (isdigit(c)) {
            // Operando: convertir char a int y apilar
            pila.apila(c - '0');
        } else {
            // Operador: desapilar dos operandos
            int op2 = pila.cima(); pila.desapila();
            int op1 = pila.cima(); pila.desapila();
            int resultado = 0;

            switch (c) {
                case '+': resultado = op1 + op2; break;
                case '-': resultado = op1 - op2; break;
                case '*': resultado = op1 * op2; break;
                case '/': 
                    if (op2 == 0) {
                        cout << "Error: división por cero.\n";
                        exit(1);
                    }
                    resultado = op1 / op2; 
                    break;
                default:
                    cout << "Operador desconocido: " << c << endl;
                    exit(1);
                }
                pila.apila(resultado);
            }
        }
    return pila.cima();

}

int main() {
    string expresion;
    cout << "Introduce la expresión postfija: ";
    cin >> expresion;

    int resultado = evaluarPosfija(expresion);
    cout << "Resultado: " << resultado << endl;

    return 0;
}