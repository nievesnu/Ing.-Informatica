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
  Componente 1:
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

using namespace std;

bool tratar_caso() {
  // Escribe aquí el código para tratar un caso de prueba
  int N;
    cin >> N;
    if (!cin || N == 0) return false;

    unordered_map<int, vector<int>> num_a_jugadores;
    vector<int> restantes(N);
    vector<string> nombres(N);

    // Leer cartones
    for (int i = 0; i < N; i++) {
        cin >> nombres[i];
        int x;
        int count = 0;

        while (cin >> x && x != 0) {
            num_a_jugadores[x].push_back(i);
            count++;
        }
        restantes[i] = count;
    }

    set<string> ganadores;
    bool bingo = false;

    // Leer números del bombo
    int x;
    while (cin >> x && !bingo) {
        if (num_a_jugadores.count(x)) {
            for (int jugador : num_a_jugadores[x]) {
                if (restantes[jugador] > 0) {
                    restantes[jugador]--;
                    if (restantes[jugador] == 0) {
                        ganadores.insert(nombres[jugador]);
                        bingo = true;
                    }
                }
            }
        }
    }

    // Puede haber más ganadores con el mismo número
    if (bingo && num_a_jugadores.count(x)) {
        for (int jugador : num_a_jugadores[x]) {
            if (restantes[jugador] == 0) {
                ganadores.insert(nombres[jugador]);
            }
        }
    }

    // Imprimir ganadores
    bool first = true;
    for (const string& nombre : ganadores) {
        if (!first) cout << " ";
        cout << nombre;
        first = false;
    }
    cout << "\n";

    return true;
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
