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
  int buscar_posicion(int inicio) const;

};

// constructor

Teatro::Teatro(): reservas(MAX_RESERVAS), num_reservas(0) { }

// Implementam aquí los restantes métodos de la clase, tanto los públicos
// como los privados

// bussqueda binaria O(logN)
int Teatro::buscar_posicion(int inicio) const {
    int izq = 0;
    int der = num_reservas - 1;
    while (izq <= der) {
        int centro = izq + (der - izq) / 2;
        if (reservas[centro].inicio == inicio) return centro;
        if (reservas[centro].inicio < inicio) izq = centro + 1;
        else der = centro - 1;
    }
    return izq;
}

bool Teatro::nueva_reserva(int inicio, int fin, string nombre){
    if (num_reservas >= MAX_RESERVAS) return false;
    int pos = buscar_posicion(inicio);
    
    if (pos > 0 && reservas[pos - 1].fin >= inicio) return false; 
    if (pos < num_reservas && reservas[pos].inicio <= fin) return false;
    
    for (int j = num_reservas; j > pos; j--) {
        reservas[j] = reservas[j - 1];
    }

    reservas[pos].inicio = inicio;
    reservas[pos].fin = fin;
    reservas[pos].nombre = nombre;

    num_reservas++;
    return true;
}

string Teatro::nombre_reserva(int num_butaca){
    
   int pos = buscar_posicion(num_butaca);

   //primero miro si la reserva tiene la butaca o si es la anterior sino esta libre
    if (pos < num_reservas && num_butaca >= reservas[pos].inicio && num_butaca <= reservas[pos].fin)  return reservas[pos].nombre;
    if (pos > 0 && num_butaca >= reservas[pos - 1].inicio && num_butaca <= reservas[pos - 1].fin) return reservas[pos - 1].nombre;
    
    return "";
}

bool tratar_caso() {
    int N, Q;
    if (!(cin >> N >> Q) || (N == 0 && Q == 0)) return false;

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
    cout << "\n"; // Es más rápido usar "\n" que endl en jueces automáticos

    for (int i = 0; i < Q; i++) {
        int butaca;
        cin >> butaca;

        string nombre = teatro.nombre_reserva(butaca);

        if (nombre == "")
            cout << "LIBRE\n";
        else
            cout << nombre << "\n";
    }

    cout << "---\n";
    return true;
}

int main() {
  while (tratar_caso()) {  }
  return 0;
}