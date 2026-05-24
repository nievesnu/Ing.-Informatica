// De postre, un chuletón
// ----------------------
// Estructuras de datos


#include <iostream>
#include <cassert>
#include <fstream>
#include <cassert>
#include <list>

using namespace std;


enum class Categoria { Primero, Segundo, Postre };

struct Plato {
  Categoria categoria;
  string nombre;
};

// Sobrecarga del operador << para imprimir platos
ostream &operator<<(ostream &out, const Plato &plato) {
  switch (plato.categoria) {
    case Categoria::Primero:
      out << "1";
      break;
    case Categoria::Segundo:
      out << "2";
      break;
    case Categoria::Postre:
      out << "P";
      break;
  }
  out << " " << plato.nombre;
  return out;
}

istream &operator>>(istream &in, Plato &plato) {
    char c;
    in >> c;
    
    switch (c) {
        case '1':
            plato.categoria = Categoria::Primero;
            break;
        case '2':
            plato.categoria = Categoria::Segundo;
            break;
        case 'P':
            plato.categoria = Categoria::Postre;
            break;
    }
    getline(in >> ws, plato.nombre);
    return in;
}


// Indica el coste en función del tamaño del parámetro de entrada
//recorrido lineal costo o(n) + o(1) de los splice = o(n) siendo n el num de platos
//se recorren de begin a pos y de pos a end
void ordenar_menu(list<Plato> &platos) {
    //vamos a en vez de ir andorreando con todos los platos a la vez moviendo its coger y mover los primeros 
    //auto pos es el ult de los 1º y de ahi empezar el sig for y mover los segundos en orden desde it = pos 
    auto pos = platos.begin();

    for (auto it = platos.begin(); it != platos.end();) {//mover primeros al inicio

        auto sig = next(it);

        if (it->categoria == Categoria::Primero) {
          platos.splice(pos, platos, it); 
          if (pos == it) ++pos;
        }

        it = sig;
    }
    
    auto inicio_segundos = pos;

    for (auto it = inicio_segundos; it != platos.end();) {//mover segundos después de primeros

      auto sig = next(it);

      if (it->categoria == Categoria::Segundo) {
        platos.splice(pos, platos, it);
        if (pos == it) ++pos;
      }
      it = sig;
    }
}


bool tratar_caso() {
  // Introduce aquí el código para tratar un caso de prueba.
  // Devuelve false si ya no hay más casos de prueba que leer,
  // true en caso contrario.
    int N;
    cin >> N;

    if (N == 0) return false;

    list<Plato> platos;
    Plato p;

    for (int i = 0; i < N; i++) {
        Plato p;
        cin >> p;
        platos.push_back(p);
    }

    ordenar_menu(platos);

    for (Plato const& p : platos) {
        cout << p <<'\n';
    }

    cout << "---\n";

    return true;
}


int main() {
  // Ejecutamos tratar_caso() hasta que nos devuelva `false`
  while (tratar_caso()) {  }
  return 0;
}

