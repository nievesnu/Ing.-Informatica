// Link y el vuelo en paravela
// ---------------------------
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
// topado con la marca de fin de entrada (-1). Por el contrario, si se ha
// encontrado con un caso de prueba y lo ha procesado, devuelve true.

// No olvides indicar y justificar el coste de la función. O(n)

bool tratar_caso() {
  int altura;
  stack <int> s;

  cin >> altura;

  if (altura == -1) return false;

  while (altura != -1)
  {
    //imaginate q nuestra pila es 5 3 1 y queremos meter el 4, el 1<4 1->pop
    // pero el 3 tambn asi q tiene q volver a comparar el top con altura y hacer pop al 3
    while (!s.empty() && s.top() <= altura) s.pop(); //aqui no se mete la primera vez pq esta vacia
    if (s.empty()) { //se mete the first y cuando altura es > a todos los anteriores pq ha eliminado toda la pila
      cout << "NO HAY" << endl;
    } else {
      cout << s.top() << endl;
    }
    s.push(altura); //aqui 1er push y ya la pila tiene algo
    cin >> altura;
  }
  cout << "---" << endl;
  return true;

}


int main() {
  // Ejecutamos tratar_caso() hasta que nos devuelva `false`
  while (tratar_caso()) { }

  return 0;
}
