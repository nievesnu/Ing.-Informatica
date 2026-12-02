/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 *      EXAMEN FINAL - CONVOCATORIA EXTRAORDINARIA
 * ---------------------------------------------------
 */

/*
 * MUY IMPORTANTE: Para realizar este ejercicio solo puedes modificar el
 * código contenido entre las etiquetas <answer> y </answer>. Toda
 * modificación fuera de esas etiquetas no se tendrá en cuenta para la
 * corrección.
 *
 * Tampoco esta permitido modificar las líneas que contienen las etiquetas
 * <answer> y </answer>, obviamente :-)
 */  


//@ <answer>
/*  
  Apellidos y nombre: ____________________________________
*/
//@ </answer>

#include <iostream>
#include <fstream>
#include <cassert>
#include <string> 

using namespace std;

/*
  Implementación de listas doblemente enlazadas circulares con nodo fantasma.
*/

template <typename Elem> class ListLinkedDouble {
private:
  struct Node {
    Elem value;
    Node *next;
    Node *prev;
  };

public:
  ListLinkedDouble() : num_elems(0) {
    head = new Node;
    head->next = head;
    head->prev = head;
  }

  ListLinkedDouble(const ListLinkedDouble &other) : ListLinkedDouble() {
    copy_nodes_from(other);
    num_elems = other.num_elems;
  }

  ~ListLinkedDouble() { delete_nodes(); }

  void push_front(const Elem &elem) {
    Node *new_node = new Node{elem, head->next, head};
    head->next->prev = new_node;
    head->next = new_node;
    num_elems++;
  }

  void push_back(const Elem &elem) {
    Node *new_node = new Node{elem, head, head->prev};
    head->prev->next = new_node;
    head->prev = new_node;
    num_elems++;
  }

  void pop_front() {
    assert(num_elems > 0);
    Node *target = head->next;
    head->next = target->next;
    target->next->prev = head;
    delete target;
    num_elems--;
  }

  void pop_back() {
    assert(num_elems > 0);
    Node *target = head->prev;
    target->prev->next = head;
    head->prev = target->prev;
    delete target;
    num_elems--;
  }

  int size() const { return num_elems; }

  bool empty() const { return num_elems == 0; };

  const Elem &front() const {
    assert(num_elems > 0);
    return head->next->value;
  }

  Elem &front() {
    assert(num_elems > 0);
    return head->next->value;
  }

  const Elem &back() const {
    assert(num_elems > 0);
    return head->prev->value;
  }

  Elem &back() {
    assert(num_elems > 0);
    return head->prev->value;
  }

  const Elem &operator[](int index) const {
    assert(0 <= index && index < num_elems);
    Node *result_node = nth_node(index);
    return result_node->value;
  }

  Elem &operator[](int index) {
    assert(0 <= index && index < num_elems);
    Node *result_node = nth_node(index);
    return result_node->value;
  }

  ListLinkedDouble &operator=(const ListLinkedDouble &other) {
    if (this != &other) {
      delete_nodes();
      head = new Node;
      head->next = head->prev = head;
      copy_nodes_from(other);
      num_elems = other.num_elems;
    }
    return *this;
  }

  void display(std::ostream &out) const;

  void display() const { display(std::cout); }

  // Esta es la operación que tienes que implementar.
  // Impleméntala más abajo, en el espacio indicado para ello.
  ListLinkedDouble quitar_duplicados();

private:
  // Cabeza de la lista
  Node *head;
  // Número de elementos de la lista
  int num_elems;

  Node *nth_node(int n) const;
  void delete_nodes();
  void copy_nodes_from(const ListLinkedDouble &other);

  // Si quieres añadir operaciones auxiliares, decláralas aquí, pero
  // impleméntalas más abajo, dentro de las etiquetas <answer> y </answer>.

  // ...

};

template <typename Elem>
typename ListLinkedDouble<Elem>::Node *
ListLinkedDouble<Elem>::nth_node(int n) const {
  int current_index = 0;
  Node *current = head->next;

  while (current_index < n && current != head) {
    current_index++;
    current = current->next;
  }

  return current;
}

template <typename Elem> void ListLinkedDouble<Elem>::delete_nodes() {
  Node *current = head->next;
  while (current != head) {
    Node *target = current;
    current = current->next;
    delete target;
  }

  delete head;
}

template <typename Elem>
void ListLinkedDouble<Elem>::copy_nodes_from(const ListLinkedDouble &other) {
  Node *current_other = other.head->next;
  Node *last = head;

  while (current_other != other.head) {
    Node *new_node = new Node{current_other->value, head, last};
    last->next = new_node;
    last = new_node;
    current_other = current_other->next;
  }
  head->prev = last;
}

template <typename Elem>
void ListLinkedDouble<Elem>::display(std::ostream &out) const {
  out << "[";
  if (head->next != head) {
    out << head->next->value;
    Node *current = head->next->next;
    while (current != head) {
      out << ", " << current->value;
      current = current->next;
    }
  }
  out << "]";
}

template <typename Elem>
std::ostream &operator<<(std::ostream &out, const ListLinkedDouble<Elem> &l) {
  l.display(out);
  return out;
}


//@ <answer>
//---------------------------------------------------------------
// Modificar a partir de aquí
// --------------------------------------------------------------

// Implementa la operación pedida a continuación. Puedes añadir los métodos
// privados auxiliares que quieras a la clase ListLinkedDouble. En ese caso,
// puedes declararlos en la definición de la clase, pero la implementación ha
// de estar aquí.


// No olvides indicar el coste de `quitar_duplicados`.

template<typename Elem>
ListLinkedDouble<Elem> ListLinkedDouble<Elem>::quitar_duplicados() {
    ListLinkedDouble<Elem> otra;
    Node* actual = head->next;
    while(actual->next!= head){
        Node* sig = actual->next;
        if(actual->value == sig->value){
            
        }

    }

}

//---------------------------------------------------------------
// No modificar por debajo de esta línea
// --------------------------------------------------------------
//@ </answer>


// Función para tratar UN caso de prueba. La función `main` llamará a esta
// función `tratar_caso` tantas veces como casos de prueba hay en la
// entrada.

bool tratar_caso() {
  // Leemos el número de elementos de la lista
  int num_elems;
  cin >> num_elems;

  if (num_elems == -1) return false;

  // Leemos los elementos de la lista
  ListLinkedDouble<char> lista;
  for (int i = 0; i < num_elems; i++) {
    string letra; cin >> letra;
    lista.push_back(letra[0]);
  }

  // Llamamos a la función pedida, e imprimimos las dos listas: `this` y la
  // lista devuelta por el método.
  ListLinkedDouble<char> resto = lista.quitar_duplicados();
  cout << lista << '\n';
  cout << resto << '\n';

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
  
  // Llamamos tantas veces a `tratar_caso` hasta que devuelva `false`
  while (tratar_caso()) { }

  // Comenta esto también si has comentado lo anterior.
#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif
  return 0;
}
