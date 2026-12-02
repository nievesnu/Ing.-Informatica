// Entramar dos listas doblemente enlazadas
// ----------------------------------------
// Estructuras de datos

#include <iostream>
#include <cassert>

using namespace std;

class ListLinkedDouble {
private:
  struct Node {
    int value;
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

  void push_front(const int &elem) {
    Node *new_node = new Node{elem, head->next, head};
    head->next->prev = new_node;
    head->next = new_node;
    num_elems++;
  }

  void push_back(const int &elem) {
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

  const int &front() const {
    assert(num_elems > 0);
    return head->next->value;
  }

  int &front() {
    assert(num_elems > 0);
    return head->next->value;
  }

  const int &back() const {
    assert(num_elems > 0);
    return head->prev->value;
  }

  int &back() {
    assert(num_elems > 0);
    return head->prev->value;
  }

  const int &operator[](int index) const {
    assert(0 <= index && index < num_elems);
    Node *result_node = nth_node(index);
    return result_node->value;
  }

  int &operator[](int index) {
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

  // El método se implementa más abajo, fuera de la definición de la clase.
  void zip(ListLinkedDouble &other);

private:
  // Declara aquí los métodos auxiliares privados que necesites,

  Node *head;
  int num_elems;

  Node *nth_node(int n) const;
  void delete_nodes();
  void copy_nodes_from(const ListLinkedDouble &other);
  void detach(Node *n);
  void attach(Node *n, Node *position);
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

// ===========================================================
// Escribe tu solución por debajo de esta línea
// ===========================================================

//coste constante O(1) pq reengancha nodos no recorre nada 
void ListLinkedDouble::attach(Node *node, Node *position) {
  node->next = position->next;
  node->prev = position;
  position->next->prev = node;
  position->next = node;
}

//coste constante O(1) pq desengancha nodos no recorre nada
void ListLinkedDouble::detach(Node *node) {
  node->prev->next = node->next;
  node->next->prev = node->prev;
}

// Implementa el método pedido aquí. No te olvides del coste.
void ListLinkedDouble::zip(ListLinkedDouble &other) {
  if (other.empty()) return;
  Node* cur = head->next;
  Node* o = other.head->next;
  while (cur != head && o != other.head) { 
    Node* o_sig = o->next;
    Node* sig = cur->next;

    detach(o);
    attach(o, cur);
    //other.num_elems--; //actualizar la lista a menos elems!!
    //num_elems++; //actualizar la lista a mas elems!!

    cur = sig; //avanzamos en ambas listas
    o = o_sig;
  }

  if (o != other.head) {
    Node* primeros = o;
    Node* ultimos = other.head->prev;
    Node* ulti = head->prev;

    ulti->next = primeros;
    primeros->prev = ulti;

    ultimos->next = head;
    head->prev = ultimos;
  }

  num_elems += other.num_elems;

  other.head->next = other.head;
  other.head->prev = other.head;
  other.num_elems = 0;
}


void tratar_caso() {
  // Escribe aquí el código para leer de la entrada
  // un caso de prueba y procesarlo.
  ListLinkedDouble xs;
  ListLinkedDouble zs;

  int N;
  cin >> N;
  for (int i = 0; i < N; i++) {
    int x;
    cin >> x;
    xs.push_back(x);
  }

  int M;
  cin >> M;
  for (int i = 0; i < M; i++) {
    int x;
    cin >> x;
    zs.push_back(x);
  }

  xs.zip(zs);
  xs.display();
  cout << "\n";
}


int main() {
  
  int num_casos;
  std::cin >> num_casos;

  while (num_casos > 0) {
    tratar_caso();
    num_casos--;
  }

  return 0;
}
