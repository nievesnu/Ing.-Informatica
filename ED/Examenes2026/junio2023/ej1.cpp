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
  Apellidos y nombre: _________________________________
*/
//@ </answer>

#include <cassert>
#include <iostream>
#include <fstream>
#include <string>

template <typename Elem> class ListLinkedSingle {
private:
  struct Node {
    Elem value;
    Node *next;
  };

public:
  ListLinkedSingle(): head(nullptr) { }

  ~ListLinkedSingle() { delete_list(head); }

  ListLinkedSingle(const ListLinkedSingle &other)
      : head(copy_nodes(other.head)) {}

  void push_front(const Elem &elem) {
    Node *new_node = new Node{elem, head};
    head = new_node;
  }

  void push_back(const Elem &elem);

  void pop_front() {
    assert(head != nullptr);
    Node *old_head = head;
    head = head->next;
    delete old_head;
  }

  void pop_back();

  int size() const;

  bool empty() const { return head == nullptr; };

  const Elem &front() const {
    assert(head != nullptr);
    return head->value;
  }

  Elem &front() {
    assert(head != nullptr);
    return head->value;
  }

  const Elem &back() const { return last_node()->value; }

  Elem &back() { return last_node()->value; }

  const Elem &operator[](int index) const {
    Node *result_node = nth_node(index);
    assert(result_node != nullptr);
    return result_node->value;
  }

  Elem &operator[](int index) {
    Node *result_node = nth_node(index);
    assert(result_node != nullptr);
    return result_node->value;
  }

  ListLinkedSingle &operator=(const ListLinkedSingle &other) {
    if (this != &other) {
      delete_list(head);
      head = copy_nodes(other.head);
    }
    return *this;
  }

  void display(std::ostream &out) const;

  void display() const { display(std::cout); }

  void ordenar_burbuja();

private:
  Node *head;

  void delete_list(Node *start_node);
  Node *last_node() const;
  Node *nth_node(int n) const;
  Node *copy_nodes(Node *start_node) const;

  // El método se implementa más abajo
  Node *desplazar_maximo(Node *tope);
};

template <typename Elem>
typename ListLinkedSingle<Elem>::Node *
ListLinkedSingle<Elem>::copy_nodes(Node *start_node) const {
  if (start_node != nullptr) {
    Node *result = new Node{start_node->value, copy_nodes(start_node->next)};
    return result;
  } else {
    return nullptr;
  }
}

template <typename Elem>
void ListLinkedSingle<Elem>::delete_list(Node *start_node) {
  if (start_node != nullptr) {
    delete_list(start_node->next);
    delete start_node;
  }
}

template <typename Elem>
void ListLinkedSingle<Elem>::push_back(const Elem &elem) {  
  Node *new_node = new Node{elem, nullptr};
  if (head == nullptr) {
    head = new_node;
  } else {
    last_node()->next = new_node;
  }
}

template <typename Elem> void ListLinkedSingle<Elem>::pop_back() {
  assert(head != nullptr);
  if (head->next == nullptr) {
    delete head;
    head = nullptr;
  } else {
    Node *previous = head;
    Node *current = head->next;

    while (current->next != nullptr) {
      previous = current;
      current = current->next;
    }

    delete current;
    previous->next = nullptr;
  }
}

template <typename Elem> int ListLinkedSingle<Elem>::size() const {
  int num_nodes = 0;

  Node *current = head;
  while (current != nullptr) {
    num_nodes++;
    current = current->next;
  }

  return num_nodes;
}

template <typename Elem>
typename ListLinkedSingle<Elem>::Node *
ListLinkedSingle<Elem>::last_node() const {
  Node *current = head;
  while (current->next != nullptr) {
    current = current->next;
  }
  return current;
}

template <typename Elem>
typename ListLinkedSingle<Elem>::Node *
ListLinkedSingle<Elem>::nth_node(int n) const {
  assert(0 <= n);
  int current_index = 0;
  Node *current = head;

  while (current_index < n && current != nullptr) {
    current_index++;
    current = current->next;
  }

  return current;
}

template <typename Elem>
void ListLinkedSingle<Elem>::display(std::ostream &out) const {
  if (head != nullptr) {
    out << head->value;
    Node *current = head->next;
    while (current != nullptr) {
      out << " " << current->value;
      current = current->next;
    }
  }
}

template <typename Elem>
std::ostream &operator<<(std::ostream &out, const ListLinkedSingle<Elem> &l) {
  l.display(out);
  return out;
}

// Algoritmo de ordenación de la burbuja. Ya está implementado, y no
// hace falta que lo cambies. Hace uso del método `desplazar_maximo` que
// sí tienes que implementar más abajo
template <typename Elem>
void ListLinkedSingle<Elem>::ordenar_burbuja() {
  // Si la lista es vacía no hacemos nada
  if (head == nullptr) return;
  // Inicialmente no hay tope
  Node *last = nullptr;
  // Mientras el tope no llegue a después de la cabeza
  while (last != head->next) {
    // Desplazamos el elemento máximo hasta el tope, y
    // el elemento situado antes se convierte en el nuevo
    // tope.
    last = desplazar_maximo(last);
  }
}


// ------------------------------------------------------------------
// Implementa el método pedido a continuación
// ------------------------------------------------------------------
//@ <answer>

// No hace falta que indiques el coste, ya que en el enunciado se dice que como mucho ha de
// ser lineal con respecto al número de elementos de la lista.
template <typename Elem>
typename ListLinkedSingle<Elem>::Node *ListLinkedSingle<Elem>::desplazar_maximo(Node *tope) {
  // Implementar
    if (head == nullptr || head == tope || head->next == tope) return head;

    Node *prev = nullptr;
    Node* cur = head;
    
    while(cur->next!= tope){
        Node* sig = cur->next;
        if(cur->value > sig->value){
            cur->next = sig->next;
            sig->next = cur;

            if (prev == nullptr) {
                head = sig;
            } else {
                prev->next = sig;
            }
            prev = sig;
        }else{
            prev = cur;
            cur = sig;
        }
    }
    return cur;  
}

//@ </answer>
// ------------------------------------------------------------------
// No modificar nada por debajo de esta línea
// ------------------------------------------------------------------



using namespace std;

bool tratar_caso() {
  int num_elems;
  cin >> num_elems;

  if (num_elems == 0) return false;

  ListLinkedSingle<int> l;
  for (int i = 0; i < num_elems; i++) {
    int x; cin >> x;
    l.push_back(x);
  }

  l.ordenar_burbuja();

  cout << l << "\n";
  return true;
}

int main() {
#ifndef DOMJUDGE
  std::ifstream in("sample1.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

  while (tratar_caso()) {}

#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif
  return 0;
}