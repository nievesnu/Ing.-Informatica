#include "stack_array.h"
#include <string>

using namespace std;

int evaluar_expresion(string exp) {
    StackArray<int> st;

    int op1, op2;
    
    // Recorremos los caracteres de izquierda a derecha.
    for (int i = 0; i < exp.length(); i++) {    
        
        switch (exp[i]) {
           case '+':
                op2 = st.top();
                st.pop();
                op1 = st.top();
                st.pop();
                st.push(op1 + op2);
                break;

            case '-':
                op2 = st.top();
                st.pop();
                op1 = st.top();
                st.pop();
                st.push(op1 - op2);
                break;

            case '*':
                op2 = st.top();
                st.pop();
                op1 = st.top();
                st.pop();
                st.push(op1 * op2);
                break;

            case '/':
                op2 = st.top();
                st.pop();
                op1 = st.top();
                st.pop();
                st.push(op1 / op2);
                break;
            
            default:
                int digito = exp[i] - '0';
                st.push(digito);
        }
    }

    return st.top();
}

int main() {
    cout << evaluar_expresion("23+") << endl;   // debe imprimir 5
    cout << evaluar_expresion("23+5*") << endl; // debe imprimir 25
    cout << evaluar_expresion("235*+") << endl; // debe imprimir 17
    cout << evaluar_expresion("34-") << endl;   // debe imprimir -1
}
