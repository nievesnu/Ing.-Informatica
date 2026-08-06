// Capítulos repetidos
// -------------------
// Estructuras de datos


// Utiliza las clases de la STL de C++ para este problema
// Añade los #include que creas necesarios

#include <iostream>
#include <cassert>
#include <unordered_map>
#include <vector>
using namespace std;


// 
// Implementa a continuación la función que trata un caso de prueba.
// Devuelve false si, en lugar de un caso de prueba, se encuentra la marca
// de fin de la entrada (EOF), o true en caso contrario.
//

bool tratar_caso() {
    int num_series;
    if (!(cin >> num_series)) return false;
        while (num_series--) {
            int num_cap;
            if (!(cin >> num_cap)) return false;
            
            unordered_map<int, int> capitulos; //num de capítulo-día
            int ini = 0;      
            int max_cont = 0;
            
            for (int j = 0; j < num_cap; j++){
                int cap;
                cin>> cap;

                if(capitulos.count(cap) && capitulos[cap] >= ini){
                    ini = capitulos[cap]+1;
                }
                capitulos[cap] = j;
                int cont = j - ini + 1;
                max_cont = max(max_cont, cont);
            }
            
            cout << max_cont << "\n";  
    }
    return true;
}


int main() {  
  while (tratar_caso()) {  }

  return 0;
}
