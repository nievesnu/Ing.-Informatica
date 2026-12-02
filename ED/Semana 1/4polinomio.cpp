// Evaluar un polinomio
// --------------------
// Estructuras de datos
//Nieves Núñez Ugena
#include <iostream>
#include <cassert>

using namespace std;


class Polinomio {
public:
    Polinomio();
    void anyadir_monomio(int coef, int exp);
    long evaluar(int valor) const;
private:
    // Introduce aquí los atributos de la representación
    // que corresponda (primera o segunda según el enunciado)
    static const int MAX = 10000;
    int grado; //el del mayor exponente
    int coeficientes[MAX + 1];

};

Polinomio:: Polinomio(){
    for (int i = 0; i < MAX+1; i++) {
        coeficientes[i] = 0;
    }
    grado = 0;  //porque el polinomio es P(x) = 0
}
void Polinomio:: anyadir_monomio(int coef, int exp){
    if (exp <= MAX) {
        coeficientes[exp] += coef;
        if (exp > grado && coeficientes[exp] != 0) {
            grado = exp;
        }else if (exp == grado && coeficientes[exp] == 0) {
            while (grado > 0 && coeficientes[grado] == 0) {
                grado--;
            }
        }
    }
}
//evaluar O(n)
long Polinomio::evaluar(int valor) const {
    long resultado = 0;
    long potencia_x = 1; //x^i de forma iterativa

    for (int i = 0; i <= grado; ++i) {
        if (coeficientes[i] != 0) {
            resultado += (long)coeficientes[i] * potencia_x;
        }
        potencia_x *= valor;
    }
    return resultado;
}

bool tratar_caso() {
    // Devuelve false si se ha leido la marca de fin
    // de entrada. Devuelve true en caso contrario
    int n, v;
    if (!(cin >> n >> v) || (n == 0 && v == 0)) {
        return false;
    }

    Polinomio p;
    for (int i = 0; i < n; ++i) {
        int coef, exp;
        cin >> coef >> exp;
        p.anyadir_monomio(coef, exp);
    }

    cout << p.evaluar(v) << "\n";
    return true;
}

int main() {
    while(tratar_caso()) { }
    return 0;
}
