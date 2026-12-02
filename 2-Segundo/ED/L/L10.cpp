/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ---------------------------------------------------
 *              Facultad de Informática
 *         Universidad Complutense de Madrid
 * ---------------------------------------------------
 */


/*
  Indica el nombre y apellidos de los componentes del grupo
  ---------------------------------------------------------
  Componente 1: Nieves Núñez Ugena
  Componente 2:
*/

#include <iostream>
#include <fstream>
#include <cassert>
// Añade los include que necesites
#include <unordered_map>
#include <vector>
#include <set>
#include <string>
#include <list>
#include <unordered_set>

using namespace std;

bool tratar_caso() {
    // Escribe aquí el código para tratar un caso de prueba
    int N;//num jugadorases
    cin >> N;
    if (!cin || N == 0) return false;
    
    unordered_map<string, unordered_set<int>> jugadoras; //persona y su carton

    string nombre;
    
    for (int i = 0; i < N; i++){
        cin >> nombre;
        unordered_set<int> carton;

        int x;
        while (cin >> x && x!=0){
            carton.insert(x); 
        }
        jugadoras[nombre] = carton;
    }
    //se lee el bombo
    set<string> ganadores; //por si hay mas de uno 
    bool bingo = false;

    int x;
    while (cin >> x && !bingo) {
      for (auto &par : jugadoras){
        if(par.second.count(x)){
            par.second.erase(x); //a la 
            if (par.second.empty()){
              ganadores.insert(par.first);
              bingo = true; //y deberia salirse del for y del while
            }
            if (bingo){
                bool primero = true;
                for (const string &ganador : ganadores) {
                    if (!primero) {
                        cout << " ";
                    }
                    cout << ganador;
                    primero = false;
                }
                cout << "\n";
            }
            return true; 
        }
      }       
    }
}

int main() {
  // Si estás ejecutando el programa en tu ordenador, las siguientes líneas
  // redirigiran cualquier lectura de cin al fichero 'sample.in'. Esto es
  // útil para no tener que teclear los casos de prueba por teclado cada vez
  // que ejecutas el programa.
  //
  // Si prefieres teclear los casos de prueba por teclado en tu ordenador,
  // comenta las líneas comprendidas entre los #ifndef y #endif
#ifndef DOMJUDGE
  std::ifstream in("sample.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif
  
  while (tratar_caso()) {  }

  // Comenta esto también si has comentado lo anterior.
#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif
  return 0;
}
