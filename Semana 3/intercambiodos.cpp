//Intercambiar de dos en dos los elementos de una lista doblemente enlazada
// Intercambiar dos a dos los elementos de una lista
// -------------------------------------------------
// Estructuras de datos

#include <iostream>
#include <cassert>
#include <string>
/*
 * Implementación del TAD Lista mediante listas doblemente enlazadas circulares.
 */

class ListLinkedDouble {
private:
  struct Node {
    std::string value;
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

  void push_front(const std::string &elem) {
    Node *new_node = new Node{elem, head->next, head};
    head->next->prev = new_node;
    head->next = new_node;
    num_elems++;
  }

  void push_back(const std::string &elem) {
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

  const std::string &front() const {
    assert(num_elems > 0);
    return head->next->value;
  }

  std::string &front() {
    assert(num_elems > 0);
    return head->next->value;
  }

  const std::string &back() const {
    assert(num_elems > 0);
    return head->prev->value;
  }

  std::string &back() {
    assert(num_elems > 0);
    return head->prev->value;
  }

  const std::string &operator[](int index) const {
    assert(0 <= index && index < num_elems);
    Node *result_node = nth_node(index);
    return result_node->value;
  }

  std::string &operator[](int index) {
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

  void display_reverse(std::ostream &out) const;

  void display() const { display(std::cout); }

  void display_reverse() const { display_reverse(std::cout);
}

  void swap2by2();

private:
  Node *head;
  int num_elems;

  Node *nth_node(int n) const;
  void delete_nodes();
  void copy_nodes_from(const ListLinkedDouble &other);
};

ListLinkedDouble::Node *ListLinkedDouble::nth_node(int n) const {
  int current_index = 0;
  Node *current = head->next;

  while (current_index < n && current != head) {
    current_index++;
    current = current->next;
  }

  return current;
}

void ListLinkedDouble::delete_nodes() {
  Node *current = head->next;
  while (current != head) {
    Node *target = current;
    current = current->next;
    delete target;
  }

  delete head;
}

void ListLinkedDouble::copy_nodes_from(const ListLinkedDouble &other) {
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

void ListLinkedDouble::display(std::ostream &out) const {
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

std::ostream &operator<<(std::ostream &out, const ListLinkedDouble &l) {
  l.display(out);
  return out;
}


// Implementa aquí la función pedida
void ListLinkedDouble::swap2by2() { //otro nombre aburrido con lo guay q es intercambiados
  //el coste es o(n) pq recorre toda la lista 1 vez n es num elems, y cada iteracion hace operaciones constante o(1) 
    Node* current = head->next;

    while (current != head && current->next != head){
    Node* first = current;
    Node* second = current->next;
    Node* next_pair = second->next;

    //estos dos son quien apunta a second y a quien apunta second por detras 
    first->prev->next = second; 
    second->prev = first->prev;

    //estos dos son quien apunta al siguiente de second y a quien apunta first por detras 
    next_pair->prev = first;
    first->next = next_pair;

    //ahora cambiamos el prev y next del siguiente a second para que apunte al primero
    second->next = first;
    first->prev = second;

    //ahora current es el siguiente a second
    current = next_pair;
    }
}

using namespace std;


// Función para tratar un caso de prueba
// Devuelve `false` si se ha encontrado con la marca de fin de entrada
// o `true` si se ha encontrado con un caso de prueba "real".
bool tratar_caso() {
  int n;
  cin >> n;

  if (!cin || n == 0) return false; // fin de entrada

  ListLinkedDouble l;

  for (int i = 0; i < n; i++) {
    string x;
    cin >> x;
    l.push_back(x);
  }

  l.swap2by2();

  cout << l << "\n";

  return true;
}

int main() {
    while (tratar_caso()) { }

    return 0;
}
