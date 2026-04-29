// Referencias cruzadas
// --------------------
// Estructuras de datos

/*Dado un texto organizado por líneas, el problema de las referencias cruzadas consiste en producir un
listado de palabras ordenado alfabéticamente, donde cada palabra del texto va acompañada de una
lista de referencias que contiene los números de todas las líneas del texto en las que aparece la palabra
en cuestión, sin repeticiones y ordenados de menor a mayor.*/

// Utiliza las clases de la STL de C++ para este problema
// Añade los #include que creas necesarios

#include <iostream>
#include <cassert>
#include <map>
#include <set>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;


// 
// Implementa a continuación la función que trata un caso de prueba.
// Devuelve false si, en lugar de un caso de prueba, se encuentra la marca
// de fin de la entrada (0), o true en caso contrario.
//

bool tratar_caso() {
    int casos;
    cin >> casos;
    if (casos == 0) return false;
    
    map<string, set<int>> dicc;
    string linea;
    for (int i = 1; i <= casos; i++) {
        getline(cin, linea); //cojo toda la linea como el leandro de los toros
        stringstream ss(linea); //esta vaina es para separar la linea en palabras luego
        string palabra;
        //el stringstream se puede hacer con find, cambiarlo!!
        while (ss >> palabra) { //mientras haya palabras en el flujo de la vaina
            transform(palabra.begin(), palabra.end(), palabra.begin(), ::tolower); //las pongo todas en minus
            /*for (char &c : palabra) { asi tambien las pongo todas en minus eh
                c = tolower(c);
            }*/
            if (palabra.length() > 2) { //si son >2 caracteres no las inserto al dicc
                dicc[palabra].insert(i);
            }
        }
    }

    for (auto it = dicc.begin(); it != dicc.end(); ++it) { //auto const& [palabra, lineas] : dicc
        string palabra = it->first;
        set<int> lineas = it->second;
        cout << palabra;
        for (auto it = lineas.begin(); it != lineas.end(); ++it) { //int l : lineas
            cout << " " << *it;
        }
        cout << "\n";
    }

    cout << "---\n";

    return true;
}


int main() {  
  while (tratar_caso()) {  }

  return 0;
}
