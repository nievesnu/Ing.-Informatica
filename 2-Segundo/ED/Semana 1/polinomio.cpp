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
    struct Monomio {
        int coeficiente;
        int exponente;
    };
    static const int MAX = 500;
    int grado; //el del mayor exponente
    int coeficientes[MAX + 1];

};

Polinomio:: Polinomio(){
    for (int i = 0; i < MAX+1; i++) {
        coeficientes[i] = 0;
    }
    grado = 0;  // porque el polinomio es P(x) = 0
}
void Polinomio:: anyadir_monomio(int coef, int exp){

}


bool tratar_caso() {
    // Devuelve false si se ha leido la marca de fin
    // de entrada. Devuelve true en caso contrario
    
}

int main() {
    while(tratar_caso()) { }
    return 0;
}
