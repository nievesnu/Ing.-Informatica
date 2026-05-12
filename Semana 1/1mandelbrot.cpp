// El conjunto de Mandelbrot
// -------------------------
// Estructuras de datos

//Nieves Núñez Ugena
#include <iostream>
#include <fstream>
#include <cassert>
#include <cmath>

class Complejo {
    //creamos la clase en public con los elementos que tiene 
    public:
    double real;
    double imaginario;
    //los inicializamos a 0
    Complejo() {
        real = 0;
        imaginario = 0;
    }
    //creamos el constructor
    Complejo(double r, double i){
        real = r;
        imaginario = i;
    }
    //sobrecarga del operador +
    Complejo operator+(const Complejo& otro) {
        Complejo resultado;
        resultado.real = real + otro.real;
        resultado.imaginario = imaginario + otro.imaginario;
        return resultado;
    }
    //sobrecarga del operador *
    Complejo operator*(const Complejo& otro) {
        Complejo resultado;
        resultado.real = real * otro.real - imaginario * otro.imaginario;
        resultado.imaginario = real * otro.imaginario + imaginario * otro.real;
        return resultado;
    }
    //funcion raiz cuadrada para calcular el módulo del número complejo
    double modulo() {
        return sqrt(real * real + imaginario * imaginario);
    }

};

using namespace std;


void tratar_caso() {
    int n;
    double r, i;
    cin >> r >> i >> n;

    Complejo c(r, i); //crear el primer complejo
    Complejo z(0, 0); //crear el complejo z, empezarlo en 0 y luego ir actualizando

    while(n!= 0){
        z = z * z + c; //z^2 = z*z  no hay una funct de elevado??
        //esta vaina me esta dando error, depurar if (z.real * z.real + z.imaginario * z.imaginario > 4)
        if (z.modulo() > 2) {   // si es mayor es divergente
            cout << "NO\n";
            return;
        }
        n--;
    }
    cout << "SI\n";
}

int main() {
    int num_casos;
    cin >> num_casos;
    
    for (int i = 0; i < num_casos; ++i) tratar_caso();
    return 0;
}