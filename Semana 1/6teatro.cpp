// Butacas en el teatro
// --------------------
// Estructuras de datos

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cassert>

using namespace std;


const int MAX_RESERVAS = 50000;

class Teatro {
public:  

  // Constructor de la clase
  Teatro();
 
  // Añade aquí la cabecera de los métodos pedidos en la práctica.
  // Implementa el constructor y los métodos fuera de la clase.
  bool nueva_reserva(int inicio, int fin, string nombre);
  string nombre_reserva(int num_butaca);

private:
  struct Reserva {
    int inicio;
    int fin;
    string nombre;
  };

  vector<Reserva> reservas;
  int num_reservas;

  // Añade la cabecera de los métodos auxiliares privados que necesites
  // Impleméntalos fuera de la clase

};

// constructor

Teatro::Teatro(): reservas(MAX_RESERVAS), num_reservas(0) { }

// Implementam aquí los restantes métodos de la clase, tanto los públicos
// como los privados

bool Teatro::nueva_reserva(int inicio, int fin, string nombre){
    int i = 0;
    bool reservado = true;
    while(i < num_reservas) {
        if(!(fin < reservas[i].inicio || inicio > reservas[i].fin)){
            reservado = false;
            return reservado;
        }
        i++;
    }i = 0;

    while (i < num_reservas && reservas[i].inicio < inicio) i++;

    for (int j = num_reservas; j > i; j--) {
        reservas[j] = reservas[j - 1];
    }

    reservas[i].inicio = inicio;
    reservas[i].fin = fin;
    reservas[i].nombre = nombre;

    num_reservas++;
    return reservado;
}


string Teatro::nombre_reserva(int num_butaca){
    
    int i = 0;
        while (i < num_reservas){
            if (reservas[i].inicio <= num_butaca &&
                num_butaca <= reservas[i].fin) {
                return reservas[i].nombre;
            }
            i++;
        }
    return "";
}

bool tratar_caso() {

    int N, Q;
    cin >> N >> Q; //reservas y consultas

    if (N == 0 && Q == 0) return false; //no hay entrada

    Teatro teatro;

    for (int i = 0; i < N; i++) {
        int inicio, fin;
        string nombre;
        cin >> inicio >> fin >> nombre;

        if (teatro.nueva_reserva(inicio, fin, nombre))
            cout << ".";
        else
            cout << "X";
    }

    cout << endl;

    //consultas
    for (int i = 0; i < Q; i++) {
        int butaca;
        cin >> butaca;

        string nombre = teatro.nombre_reserva(butaca);

        if (nombre == "")
            cout << "LIBRE" << endl;
        else
            cout << nombre << endl;
    }

    cout << "---" << endl;

    return true;
}

int main() {
  while (tratar_caso()) {  }
  return 0;
}