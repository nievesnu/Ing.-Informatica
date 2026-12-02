// Hundido y vencido
// -----------------
// Estructuras de datos


// Utiliza las clases de la STL de C++ para este problema
// Añade los #include que creas necesarios

#include <iostream>
#include <cassert>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;


// 
// Implementa a continuación la función que trata un caso de prueba.
// Devuelve false si, en lugar de un caso de prueba, se encuentra la marca
// de fin de la entrada (0 0), o true en caso contrario.
//


bool tratar_caso() {
    int N, C, T;
    if (!(cin >> N >> C) || (N == 0 && C == 0)) return false;
    string entrada, jugador, casilla, atacante, casilla_atacada;
    unordered_map<string, vector<string>> jug_buques; //casilla y jugador q la tiene (lista jugadores)
    unordered_map<string, int> barcos_restantes;
    for (int j = 0; j < N; j++){
       cin >> jugador;
       barcos_restantes[jugador] = C;
       for (int i = 0; i < C; i++){
            cin >> casilla;
            jug_buques[casilla].push_back(jugador);  
        }    
    }

    cin >> T;
    
    for (int t = 0; t < T; t++) {
        cin >> atacante >> casilla_atacada;
        if(jug_buques[casilla_atacada].empty() || !jug_buques.count(casilla_atacada)){
            cout << "AGUA" << endl;
        }else{
            bool vencido = false;
            bool hundido = false;
            bool pirata = false;
            for (const string& atacado : jug_buques[casilla_atacada]){ 
                if(atacado != atacante){
                    barcos_restantes[atacado]--; //si el atacante esta en la casilla su barco no se hunde
                    if (barcos_restantes[atacado] == 0) {
                        vencido = true;
                    } else {
                        hundido = true;
                    }
                } else { 
                    pirata = true;
                }
            }
            jug_buques[casilla_atacada].clear(); //eliminamos a todos los jugadores
            if(pirata){ //si habia un atacante en la casilla se le a;ade
                jug_buques[casilla_atacada].push_back(atacante); //volvemos a meter al atacante
            }
            if (vencido) {
                cout << "VENCIDO" << endl;
            } else if (hundido) {
                cout << "HUNDIDO" << endl;
            } else { // el atacante ha apuntado a sus barcos -> AGUA
                cout << "AGUA" << endl;
            }; 
        }
                    
    }
    cout << "---" << endl;
    return true;
}


int main() {  
  while (tratar_caso()) {  }

  return 0;
}
