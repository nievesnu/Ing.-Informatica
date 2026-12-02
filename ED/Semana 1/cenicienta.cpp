/*
https://aceptaelreto.com/problem/statement.php?id=278

*/

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ----------------------------
// AQUÍ IMPLEMENTA TU CLASE Tiempo
// ----------------------------
class Tiempo {
public:
    int dias;
    int horas;
    int minutos;
    int segundos;

    // Constructor desde string "DD:HH:MM:SS" o "HH:MM:SS"
    Tiempo(const string &s) {
        // TODO: parsea el string y llena dias, horas, minutos, segundos
        // Si el string tiene 3 partes -> HH:MM:SS
        // Si tiene 4 partes -> DD:HH:MM:SS
    }

    // Suma otro tiempo al actual, devuelve nuevo objeto Tiempo
    Tiempo sumar(const Tiempo &otro) const {
        // TODO: implementar suma de tiempos considerando el carry
        return Tiempo("00:00:00:00"); // placeholder
    }

    // Devuelve true si este tiempo < otro tiempo
    bool esMenorQue(const Tiempo &otro) const {
        // TODO: implementar comparación
        return false; // placeholder
    }
};

// ----------------------------
// FUNCIÓN MAIN
// ----------------------------
int main() {
    int numeroCasos;
    cin >> numeroCasos;
    cin.ignore(); // Para limpiar el salto de línea

    for (int caso = 0; caso < numeroCasos; caso++) {
        string tiempoLimiteStr;
        getline(cin, tiempoLimiteStr);

        Tiempo tiempoLimite(tiempoLimiteStr);

        Tiempo tiempoTotal("00:00:00:00"); // Inicializamos en 0

        while (true) {
            string tareaStr;
            cin >> tareaStr;

            if (tareaStr == "00:00:00") {
                break; // fin de la lista de tareas
            }

            Tiempo tarea(tareaStr);
            tiempoTotal = tiempoTotal.sumar(tarea);
        }

        // Saltamos al final de la línea por si hay más casos
        cin.ignore();

        if (tiempoTotal.esMenorQue(tiempoLimite)) {
            cout << "SI" << endl;
        } else {
            cout << "NO" << endl;
        }
    }

    return 0;
}
