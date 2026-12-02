#include "list_array.h"
#include "StackArray.h"
#include <string>

using namespace std;

int evaluar_expresion(string exp) {
    StackArray<int> st;

    // Recorremos los caracteres de izquierda a derecha.
    for (int i = 0; i < exp.length(); i++) {    
        
        switch (exp[i]) {
            case '+':
                // ... completar ...
                break;

            case '-':
                // ... completar ...
                break;

            case '*':
                // ... completar ...
                break;

            case '/':
                // ... completar ...
                break;
            
            default:

                // ... completar ...
                break;
        }
    }

    return /* completar */ 0;
}

int main() {
    cout << evaluar_expresion("23+") << endl;   // debe imprimir 5
    cout << evaluar_expresion("23+5*") << endl; // debe imprimir 25
    cout << evaluar_expresion("235*+") << endl; // debe imprimir 17
    cout << evaluar_expresion("34-") << endl;   // debe imprimir -1
}
