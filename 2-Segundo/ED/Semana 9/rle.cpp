// Compresión RLE
// ---------------
// Estructuras de datos


// Utiliza las clases de la STL de C++ para este problema
// Añade los #include que creas necesarios

#include <iostream>
#include <cassert>
#include <map>
#include <sstream>

using namespace std;


// 
// Implementa a continuación la función que trata un caso de prueba.
// Devuelve false si, en lugar de un caso de prueba, se encuentra la marca
// de fin de la entrada (0 0), o true en caso contrario.
//

bool tratar_caso() {
  // ...
    map<int, string> dibujo; //posicion y color
    //ahora ya tengo el dicc para el mapa del dibujo
    int ancho, alto, tramo;
    cin >> ancho >> alto;
    cin >> tramo;
    //le he metido los dos primeros inputs q son el tama;o y el tramo
    if (ancho == 0 && alto == 0 || tramo == 0) return false;
    int pos_act = 1; //este me va a ayudar con el diccionario del mapa
    //uso el tramo para leer los pares
    for (int i = 0; i < tramo; i++)
    {
        int longitud;
        string color;
        cin >> longitud >> color;
        dibujo[pos_act] = color; //
        pos_act += longitud;
    }
    //la cuarta linea para el bucle de coordenadas
    int consultas;
    cin >> consultas;

    while (consultas--) //meto las coordenadas y la busco en el mapa con (y-1)*ancho + x
    {
        int coo_x, coo_y;
        cin >> coo_x >> coo_y;

        int pos_buscar = (coo_y -1)*ancho + coo_x;
        auto it = dibujo.upper_bound(pos_buscar);
        --it; //sin esto hace como un pixel mas ns bien pq
        cout << it->second << "\n";
    }

    cout << "---\n";    
    return true;
}


int main() {  
  while (tratar_caso()) {  }

  return 0;
}
