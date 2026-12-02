// Wordle numérico
// ---------------
// Estructuras de datos

#include <iostream>
#include <cassert>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

const int MAX_ELEMS = 2000;

class Multiconjunto
{
public:
  // Implementa las operaciones necesarias.
  // No olvides el coste!
  Multiconjunto(){ // o(1)
    num_elems = 0;
  }

  void anyadir(int elem){
    int pos = buscar_posicion(elem);

    if (pos < num_elems && elems[pos].valor == elem){
      elems[pos].multiplicidad++;
    }else if (num_elems < MAX_ELEMS){
      for (int j = num_elems; j > pos; --j){
        elems[j] = elems[j - 1];
      }
      elems[pos].valor = elem;
      elems[pos].multiplicidad = 1;
      num_elems++;
    }
  }

  void eliminar(int elem){
    int pos = buscar_posicion(elem);

    if (pos < num_elems && elems[pos].valor == elem){
      elems[pos].multiplicidad--;

      if (elems[pos].multiplicidad == 0){
        for (int j = pos; j < num_elems - 1; ++j){
          elems[j] = elems[j + 1];
        }
        num_elems--;
      }
    }
  }

  // O(log N)
  bool pertenece(int elem) const{
    int pos = buscar_posicion(elem);
    return (pos < num_elems && elems[pos].valor == elem);
  }

private:
  struct Elem{
    int valor;
    int multiplicidad;
  };
  Elem elems[MAX_ELEMS];
  int num_elems;
  int buscar_posicion(int elem) const{
    int izq = 0, der = num_elems - 1;
    while (izq <= der){
      int centro = izq + (der - izq) / 2;
      if (elems[centro].valor == elem) return centro;
      if (elems[centro].valor < elem) izq = centro + 1;
      else der = centro - 1;
    }
    return izq;
  }
};

// Función que trata un caso de prueba.
// Devuelve false si se ha leído el 0 que marca el fin de la entrada,
// o true en caso contrario.
bool tratar_caso()
{
  // Implementar

  int m;
  cin >> m;
  if (m == 0) return false;

  vector<int> secreta(m);
  vector<int> intento(m);

  for (int i = 0; i < m; ++i)
    cin >> secreta[i];
  for (int i = 0; i < m; ++i)
    cin >> intento[i];

  string resultado(m, '.');
  Multiconjunto disponibles;

  for (int i = 0; i < m; ++i){
    if (secreta[i] == intento[i]){
      resultado[i] = '#';
    }
    else{
      disponibles.anyadir(secreta[i]);
    }
  }

  for (int i = 0; i < m; ++i){
    if (resultado[i] != '#'){
      if (disponibles.pertenece(intento[i])){
        resultado[i] = 'O';
        disponibles.eliminar(intento[i]);
      }
      else{
        resultado[i] = '.';
      }
    }
  }

  cout << resultado << "\n";
  return true;
}

int main(){
  while (tratar_caso()){
    
  }

  return 0;
}
