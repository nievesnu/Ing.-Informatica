// Matrices de Toeplitz
// --------------------
// Estructuras de datos

#include <iostream>
#include <fstream>
#include <list>

using namespace std;

/*Coste temporal: O(n * m)
Donde: n = número de filas m = número de columnas
Se recorren todos los elementos de la matriz una sola vez mediante iteradores.*/
bool es_toeplitz(const list<list<int>> &matriz) {
    auto it_fila = matriz.begin();
    auto fila_anterior = it_fila; //Primera fila
    ++it_fila; //esta la primera it es la segunda fila

    while (it_fila != matriz.end()) {
        auto it_ant = fila_anterior->begin(); //it a la primera fila
        auto it_act = it_fila->begin();//it a la segunda
        it_act++; //este coincide con el primer elem de la fila anterior
        while (it_act!=it_fila->end()){
            if(*it_ant != *it_act) return false;
            ++it_act;
            ++it_ant;
        }   
        
        //cambio la fila ant a la q comparaba y esa a su sig
        fila_anterior = it_fila;
        ++it_fila;
    }
    return true;
}

bool tratar_caso() {

    list<list<int>> matriz;

    int num;
    cin >> num;

    if (num == 0) return false;

    while (num != 0) {

        list<int> fila;        
        
        fila.push_back(num);
        cin >> num;
        
        while (num != 0) {
            fila.push_back(num);
            cin >> num;
        }

        matriz.push_back(fila);

        cin >> num;
    }

    if (es_toeplitz(matriz)) {
        cout << "SI\n";
    }
    else {
        cout << "NO\n";
    }

    return true;
}

int main() {
    while (tratar_caso()) { }
    return 0;
}