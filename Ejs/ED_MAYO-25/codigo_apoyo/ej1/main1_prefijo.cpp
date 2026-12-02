/* NO MODIFICAR */


#include <iostream>
#include <string>
#include "cola.h"

using namespace std;


bool ejecuta_caso() {
    int n;
    cin >> n;
    if (n == -1) return false;
    else {
        Cola<int> c, resultado;
        unsigned int k;
        for (int i = 0; i < n; i++) {
            int v;
            cin >> v;
            c.pon(v);
        }
        cin >> k;
        resultado = c.prefijo(k);
        cout << "PREFIJO: ";
        resultado.imprime();
        cout << " # ";
        cout << "RECEPTORA: ";
        c.imprime();
        cout << endl;
      }
      return true;
  }


int main() {
    while (ejecuta_caso());
    return 0;
}