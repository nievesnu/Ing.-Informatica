/* ----------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ----------------------------------------------------
 *   Examen final. Convocatoria ordinaria (mayo 2024)
 *                   Ejercicio 1      
 * ----------------------------------------------------
 */

/*
 * MUY IMPORTANTE: Para realizar este ejercicio solo puedes modificar el
 * código contenido entre las etiquetas <answer> y </answer>. Toda
 * modificación fuera de esas etiquetas no está permitida, salvo para añadir
 * directivas #include.
 *
 * Tampoco esta permitido modificar las líneas que contienen las etiquetas
 * <answer> y </answer>, obviamente :-)
 */

//@ <answer>
/*
 * Nombre y apellidos: ____________________________________________
 */
//@ </answer>


#include <iostream>
#include <fstream>
#include <list>
#include <string>
#include <cctype>
#include <stack>
// Añade los #include que necesites

using namespace std;


// ------------------------------------------------------------------
// Modificar a partir de aquí
// ------------------------------------------------------------------
//@ <answer>

// Escribe la función pedida. ¡No te olvides del coste!
int comprueba_indentacion(const list<pair<int, char>> lineas) {
  // Completar
  stack<int> pila;
  pila.push(0);
  int fallo = -1;
  int linea_actual = 1;
  auto it = lineas.begin();
  while(it!=lineas.end() && fallo == -1){
    auto [indentacion, ch] = *it;
    if(!(indentacion > pila.top())){
      if(ch == '{'){
        fallo = linea_actual;
      }else pila.push(indentacion);
    }else{
      if(indentacion!= pila.top()){
        fallo = linea_actual; 
      }
      if(ch =='}'){
        pila.pop();
      }
    }
    linea_actual++;
    it++;
  }
  return linea_actual; //si todo ha
}

//@ </answer>
// ------------------------------------------------------------------
// No modificar a partir de aquí
// ------------------------------------------------------------------


// Función para tratar un caso de prueba
bool tratar_caso() {
  // Cada caso comienza con el número de líneas del programa
  int num_lineas;
  cin >> num_lineas;

  // Si hay cero líneas, terminamos
  if (num_lineas == 0) return false;

  // Tras leer el número, pasamos a la siguiente línea, que va
  // a ser la línea 1 del programa.
  cin.ignore(10, '\n');

  list<pair<int, char>> lineas;

  for (int i = 0; i < num_lineas; i++) {
    // Para cada línea, la leemos de la entrada
    string l;
    getline(cin, l);

    // Contamos los espacios que hay antes del primer carácter no blanco
    int indent = 0;
    while (isspace(l[indent])) {
      indent++;
    }

    // Insertamos el par correspondiente en `lineas`
    lineas.push_back({indent, l[indent]});
  }

  // Llamamos a la función pedida
  int result = comprueba_indentacion(lineas);

  // Imprimimos el resultado
  if (result == -1) {
    cout << "CORRECTO\n";
  } else {
    cout << result << "\n";
  }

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
  std::ifstream in("sample1.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

  // Llamamos a `tratar_caso` hasta que se agoten los casos de prueba
  while (tratar_caso()) { }

  // Comenta esto también si has comentado lo anterior.
#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif
  return 0;
}
