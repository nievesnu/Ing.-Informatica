// Cadenas expansivas
// ------------------
// Estructuras de datos

// Añade los #include que creas necesarios

#include <iostream>
#include <fstream>
#include <utility>
#include <unordered_map>


using namespace std;

pair<char, int> mayor_frecuencia(const string &palabra_inicial, int n) { //O(26^2) constante

  // Implementa tu solución aquí en función de la palabra y el número de expansiones
  // pasados como parámetro.
  //
  // Indica el coste en función de la longitud L de la cadena inicial y el número N de expansiones
  // que queremos realizar.
    unordered_map<string, int> rep;    
    unordered_map<char, int> letras;

    auto c = palabra_inicial.begin();
    auto c2 = ++palabra_inicial.begin();

    while (c2!= palabra_inicial.end()){
        string clave = string() + *c + *c2;
        rep[clave]++;
        letras[*c]++;
        c++; 
        c2++;
    }
    letras[*c]++;

    for (int i = 0; i < n; i++)
    {
        unordered_map<string, int> rep2;    
        for (const auto &[seg, num] : rep){
            char nuevo = (seg[0] - 65 + seg[1] - 65) % 26 + 65; //esta movie es un flow desconocido pq no me se los codigos ascii 65 es a
            letras[nuevo] += num;
            string seg2 = string() + seg[0]  + nuevo;
            string seg3 = string() + nuevo + seg[1];
            rep2[seg2] += num;
            rep2[seg3] += num;
        }
        rep = rep2;
    }
    
    char max_char; 
    int max_rep = -1;
    for (auto &[c,n]:letras)
    {
        if (n > max_rep){
            max_rep = n; max_char = c;
        }else if (n == max_rep && max_char > c) max_char = c;
    }
    
    return {max_char, max_rep};
}


bool tratar_caso() {  
  // Leemos los datos de la entrada.
  string palabra_inicial;
  int num_expansiones;
  cin >> palabra_inicial >> num_expansiones;
  
  // Si no hemos podido leer lo anterior porque hemos llegado al fin de fichero,
  // devolvemos false
  if (cin.eof()) return false;

  // En caso contrario, tratamos el caso de prueba y devolvemos true
  //auto [c, num_veces] = mayor_frecuencia(palabra_inicial, num_expansiones);
  cout << mayor_frecuencia(palabra_inicial, num_expansiones).first << ' ' << mayor_frecuencia(palabra_inicial, num_expansiones).second << '\n';

  return true;
}

int main() {
  while (tratar_caso()) {  }

  return 0;
}
