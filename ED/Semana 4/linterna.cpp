// El juego de la linterna
// -----------------------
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

using namespace std;



// Implementa aquí la función para tratar UN caso de prueba. La función
// devuelve false si, en lugar de encontrarse con un caso de prueba, se ha
// topado con la marca de fin de fichero. Por el contrario, si se ha
// encontrado con un caso de prueba y lo ha procesado, devuelve true.

// No olvides indicar y justificar el coste de la función.

bool tratar_caso() {
    int sobris;
    if (!(cin >> sobris)) return false;
    assert(sobris >=3);

    deque<int> fila;
    int altura;
    
    for (int i = 0; i < sobris; i++)
    {
      cin >> altura;
      fila.push_back(altura); //aqui entra 5 1 4 3 2
    }

    stack<int> pila; //para los altos
    int medio = -1; //para el 3/mediano
    bool encontrado = false; //para el patron

    while (!fila.empty() && !encontrado) { //aqui vamos a ver si: primero < tercero < segundo ej 1 4 2

        int actual = fila.back(); //aqui act es 2 | 3 |4 | 1 | 5
        fila.pop_back();

        if (actual < medio) { // se mete por prim vez en 1 < 3(m) 
            encontrado = true; //hay patr'on 1<3<4 con orden 1 4 3
        }

        while (!pila.empty() && actual > pila.top()) { // 3>2 | 4>3 
            medio = pila.top(); //medio 2 pila vacia | m3 p vacia | 
            pila.pop();
        }

        pila.push(actual); 
        // pila = [2] medio = -1 | p 3 m 2 | p 4 m 3 | 
    }

    if (encontrado)
        cout << "ELEGIR OTRA\n";
    else
        cout << "SIEMPRE PREMIO\n";

    return true;
    

}


int main() {
  // Ejecutamos tratar_caso() hasta que nos devuelva `false`
  while (tratar_caso()) { }

  return 0;
}
