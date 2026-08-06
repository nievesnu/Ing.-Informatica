// Paréntesis equilibrados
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

using namespace std;



// Implementa aquí la función para tratar UN caso de prueba. La función
// devuelve false si, en lugar de encontrarse con un caso de prueba, se ha
// topado con la marca de fin de fichero. Por el contrario, si se ha
// encontrado con un caso de prueba y lo ha procesado, devuelve true.

// No olvides indicar y justificar el coste de la función.

bool tratar_caso() {
    stack<char> s;
    string linea;
    getline(cin, linea);
    bool eq = true;
    
    for (char c : linea) {
        if (c == '(' || c == '{' || c == '['){
            s.push(c);
        } else if (c == ')' || c == '}' || c == ']'){
            
            if (s.empty()){
                eq = false; 
                break;
            }            
            char top = s.top();
            if ((c == ')' && top == '(') || (c == ']' && top == '[') || (c == '}' && top == '{')) {
                s.pop();
            } else {
                eq = false;
                break;
            }
        }
    }
    if (!s.empty()) eq = false;

    cout << (eq ? "SI" : "NO") << endl;
    return eq;
}


int main() {
  // Ejecutamos tratar_caso() hasta que nos devuelva `false`
  while (tratar_caso()) { }

  return 0;
}
