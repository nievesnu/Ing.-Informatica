/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ---------------------------------------------------
 *              Facultad de Informática
 *         Universidad Complutense de Madrid
 * ---------------------------------------------------
 */
 
 /*
 * MUY IMPORTANTE: Para realizar este ejercicio solo podéis
 * modificar el código contenido entre las etiquetas <answer>
 * y </answer>. Toda modificación fuera de esas etiquetas está
 * prohibida, pues no se tendrá en cuenta para la corrección.
 *
 * Tampoco esta permitido modificar las líneas que contienen
 * las etiquetas <answer> y </answer>, obviamente :-)
 */

//@ <answer>
/*
  Apellidos y nombre: 
*/
//@ </answer>


#include <iostream>
#include <fstream>
#include <string>
#include <cassert>

using namespace std;

// Implementación de listas enlazadas dobles circulares
// con nodo fantasma.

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

  // Se implementa más abajo
  void rotar_derecha();


private:
  Node *head;
  int num_elems;

  Node *nth_node(int n) const;
  void delete_nodes();
  void copy_nodes_from(const ListLinkedDouble &other);

  // Declara aquí las operaciones privadas que necesites, pero
  // impleméntalas más abajo, junto a la implementación de
  // rotar_derecha()
  // Desengancha un nodo de la lista enlazada
  void dettach(Node *n);
  // Engancha un nodo a una lista enlazada, justo antes de position
  void attach(Node *n, Node *position);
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


// ---------------------------------------------------------------------------
// Escribe tu solución a continuación.
//
// Puedes definir las funciones privadas auxiliares que necesites. En este caso,
// decláralas en la clase, pero impleméntalas aquí, dentro de las etiquetas <answer> 
// y </answer>
//@ <answer>
// ---------------------------------------------------------------------------

template <typename Elem>
void ListLinkedDouble<Elem>::dettach(Node* quitar) {
    quitar->next->prev = quitar->prev;
    quitar->prev->next = quitar->next;
}

template <typename Elem>
void ListLinkedDouble<Elem>::attach(Node* actual, Node* pos) {
    actual->next = pos; 
    actual->prev = pos->prev;
    pos->prev->next = actual;
    pos->prev = actual;
}

//o(N) recorre la lista entera a lmenos 1 vez 
template <typename Elem>
void ListLinkedDouble<Elem>::rotar_derecha() {
  // Implementar
  // ¡No te olvides del coste!
    if (num_elems < 3) return;

    Node *cur = head->next;

    if (cur != head) {
        detach(cur);

        while (cur->next != head && cur->next->next != head) {
            Node *sig = cur->next->next;
            attach(cur, sig);
            detach(sig);
            cur = sig;
        }
    
        attach(cur, head->next);
    }
}

// ---------------------------------------------------------------------------
// No modifiques nada por debajo de esta línea
// ---------------------------------------------------------------------------
//@ </answer>

// Función que trata un caso de prueba
bool tratar_caso() {
  int num_elems;
  cin >> num_elems;
  if (cin.eof()) return false;

  // Leemos la lista de entrada
  ListLinkedDouble<string> lista;
  for (int i = 0; i < num_elems; i++) {
    string elem; cin >> elem;
    lista.push_back(elem);
  }

  // Llamamos al método pedido
  lista.rotar_derecha();

  // Imprimimos el resultado
  cout << lista << "\n";
  return true;
}

int main() {
#ifndef DOMJUDGE
  std::ifstream in("sample1.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif
  
  // Llamamos a tratar_caso varias veces hasta que devuelva false
  while (tratar_caso()) { }

#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif
  return 0;
}