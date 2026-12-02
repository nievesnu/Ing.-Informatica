// Me pilló el toro
// ----------------
// Estructuras de datos

/*La evaluación continua se le ha ido de las manos al profesor. Les pide a los
alumnos que no lo dejen todo para el final pero él no predica con el ejemplo.
Ahora tiene todos los ejercicios que los alumnos han ido entregando durante
todo el año en una pila de folios y le toca revisarlos. Los ejercicios o están bien
(y entonces puntúan positivamente) o están mal (y entonces restan).
Al final del día quiere tener imprimida una lista con los nombres de todos los
alumnos ordenados alfabéticamente y su puntuación en la evaluación continua
(resultado de sumar todos los ejercicios que tienen bien menos los que tienen
mal). Si un alumno tiene un 0 como balance, no debería aparecer en la lista.
¿Puedes ayudar al profesor?*/

// Utiliza las clases de la STL de C++ para este problema
// Añade los #include que creas necesarios

#include <iostream>
#include <cassert>
#include <map>
#include <string>

using namespace std;


// 
// Implementa a continuación la función que trata un caso de prueba.
// Devuelve false si, en lugar de un caso de prueba, se encuentra la marca
// de fin de la entrada (0), o true en caso contrario.
//

bool tratar_caso() {
  int ejercicios;
  cin >> ejercicios;
  
  map <string, int> alumnos; //el nombre y la nota
  string nombre, resultado;
  

  if (cin.eof()) return false;
  if (ejercicios == 0) return false;
  else{
        for (int i = 0; i < ejercicios; i++){
            cin.ignore('\n', 10);
            getline(cin, nombre);
            cin >> resultado;
            alumnos.insert({nombre, 0});
            if (resultado == "CORRECTO") {
               alumnos.at(nombre)++;   // suma 1
            } else {
                alumnos.at(nombre)--;   // resta 1
            }
        }
        
        for (auto it = alumnos.begin(); it != alumnos.end(); ++it) {
            if (it->second != 0) {
                cout << it->first << ", " << it->second << "\n";
            }
           
        }
        cout << "---\n";
    }
    return true;
}


int main() {  
  while (tratar_caso()) {  }

  return 0;
}