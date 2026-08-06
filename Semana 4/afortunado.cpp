// El alumno afortunado
// --------------------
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
#include <deque>
#include <queue>

using namespace std;



// Implementa aquí la función para tratar UN caso de prueba. La función
// devuelve false si, en lugar de encontrarse con un caso de prueba, se ha
// topado con la marca de fin de entrada (0 0). Por el contrario, si se ha
// encontrado con un caso de prueba y lo ha procesado, devuelve true.

// No olvides indicar y justificar el coste de la función.

bool tratar_caso() {
    queue<int> q;
    int a, s; //los a lumnos los que se s alta

    cin >> a >> s;
    if (a == 0 && s == 0) return false;
    
    for (int i = 1; i <= a; i++) { //meto a los alumnos a la cola
       q.push(i);
    }

    while (q.size() > 1) {

        for (int i = 0; i < s; i++) //voy mandando al final los primeros s veces, 
        {
            int x = q.front();
            //cout << "x es " << x << endl;
            q.pop();
            q.push(x);
            //cout << "back es " << q.back() << endl; compruebo q es el mismo
            //cout << "front es " << q.front() << endl; miro quien esta al frente jeje
        }
        q.pop(); //elimino fuera del for al que ha quedado primero
    }
    cout << q.front() << '\n'; //el que queda es el afortunado y solo puede quedar 1
    return true;
}


int main() {
  // Ejecutamos tratar_caso() hasta que nos devuelva `false`
  while (tratar_caso()) { }

  return 0;
}
