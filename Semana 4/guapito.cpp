// Huyendo del guapito
// -------------------
// Estructuras de datos


/*
  En este ejercicio solamente pueden utilizarse las colecciones vistas durante
  esta semana: pilas, colas, o dobles colas.

  En lugar de utilizar las implementaciones vistas en clase, utilizad las que
  vienen implementadas en la biblioteca estándar de C++, que son las
  siguientes:

  - queue, definida en el fichero de cabecera <queue>
    Documentación: https://en.cppreference.com/w/cpp/container/queue

  - stack, definida en el fichero de cabecera <stack>
    Documentación: https://en.cppreference.com/w/cpp/container/stack

  - deque, definida en el fichero de cabecera <deque>
    Documentación: https://en.cppreference.com/w/cpp/container/deque

  Añade los #include con los ficheros de cabecera del TAD o los TADs que
  vais a utilizar.
*/


#include <iostream>
#include <cassert>
#include <string> 
#include <stack>
#include <deque>
#include <queue>
#include <vector>

using namespace std;

// Implementa aquí la función para tratar UN caso de prueba. 
// No olvides indicar y justificar el coste de la función.

bool tratar_caso() {
    int N, M, T; 
    cin >> N >> M >> T;

    if (cin.eof()) return false;

    string examen, conduccion;
    cin >> examen;
    cin >> conduccion;

    queue<int> q; //ids personas en orden de cita
    vector<int> intentos(M, 0);

    for (int i = 0; i < M; i++) {
        q.push(i);
    }

    int horas_totales = N * T;
    
    for (int s = 0; s < horas_totales; s++) {
        if (q.empty()) {
            continue; 
        }

        int persona = q.front();
        q.pop();

        char examinador = examen[s % N];
        char drive = conduccion[persona];

        intentos[persona]++;
        bool pass = false;

        if (examinador == 'G') {
            pass = false; //guapito suspende siempre
        }
        else if (examinador == 'A') {
            pass = (drive == 'B'); //Agapita es dura pero justa
        }
        else { //Benito
            if (intentos[persona] <= 2) {
                pass = (drive == 'B'); //primeras dos veces evalúa como Agapita
            } else {
                pass = true; //a partir de la tercera vez aprueba a todos
            }
        }

        if (!pass) {
            q.push(persona);
        }
    }

    cout << q.size() << "\n";
    return true;
}


int main() {

  // Ejecutamos tratar_caso() hasta que devuelva false
  while (tratar_caso()) { }

  return 0;
}
