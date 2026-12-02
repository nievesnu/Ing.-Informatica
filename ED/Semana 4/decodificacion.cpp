// Decodificación de mensajes
// --------------------------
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

bool esVocal(char c) {
    c = tolower(c);

    return c == 'a' || c == 'e' ||
           c == 'i' || c == 'o' ||
           c == 'u';
}

bool tratar_caso() {
    stack<char> s, aux;
    queue<char> q, x;
    string linea;
    char c;

    getline(cin, linea);
    if (cin.eof()) return false;

    int i = 0;
    while (i < linea.length()) {
        q.push(linea[i]); 
        i++;
        if (i < linea.length()) {
            s.push(linea[i]); 
            i++;
        }
    }

     while (!q.empty()) {
        x.push(q.front());
        q.pop();
    }

    while (!s.empty()) {
        x.push(s.top());
        s.pop();
    }

    //parte 2
    while (!x.empty()) {
        char c = x.front();
        x.pop();

        if (!esVocal(c)) {
            aux.push(c);
        }
        else { //vaciar consonantes invertidas
            
            while (!aux.empty()) {
                cout << aux.top();
                aux.pop();
            }

            cout << c;
        }
    }

    while (!aux.empty()) {
        cout << aux.top();
        aux.pop();
    }

    cout << '\n';
    return true; 

} //triste no usar aureliano buendia porque habia mas de setecientos


int main() {
  // Ejecutamos tratar_caso() hasta que nos devuelva `false`
  while (tratar_caso()) { }

  return 0;
}


