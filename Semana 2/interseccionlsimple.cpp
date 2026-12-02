// Intersección de dos listas enlazadas simples
// --------------------------------------------
// Estructuras de datos

#include <iostream>
#include <cassert>

/*
 * Implementación del TAD Lista mediante listas enlazadas simples.
 */

class ListLinkedSingle {
private:
  struct Node {
    int value;
    Node *next;
  };

public:
  ListLinkedSingle() {
    head = new Node;
    head->next = nullptr;
  }

  ~ListLinkedSingle() { delete_list(head); }

  ListLinkedSingle(const ListLinkedSingle &other)
      : head(copy_nodes(other.head)) {}

  void push_front(const int &elem) {
    Node *new_node = new Node{elem, head->next};
    head->next = new_node;
  }

  void push_back(const int &elem);

  void pop_front() {
    assert(head->next != nullptr);
    Node *old_head = head->next;
    head->next = head->next->next;
    delete old_head;
  }

  void pop_back();

  int size() const;

  bool empty() const { return head->next == nullptr; };

  const int &front() const {
    assert(head->next != nullptr);
    return head->next->value;
  }

  int &front() {
    assert(head->next != nullptr);
    return head->next->value;
  }

  const int &back() const { return last_node()->value; }

  int &back() { return last_node()->value; }

  const int &at(int index) const {
    Node *result_node = nth_node(index);
    assert(result_node != nullptr);
    return result_node->value;
  }

  int &at(int index) {
    Node *result_node = nth_node(index);
    assert(result_node != nullptr);
    return result_node->value;
  }

  void display(std::ostream &out) const;

  void display() const { display(std::cout); }

  void intersect(const ListLinkedSingle &other);

private:
  Node *head;

  void delete_list(Node *start_node);
  Node *last_node() const;
  Node *nth_node(int n) const;
  Node *copy_nodes(Node *start_node) const;
};

ListLinkedSingle::Node *ListLinkedSingle::copy_nodes(Node *start_node) const {
  if (start_node != nullptr) {
    Node *result = new Node{start_node->value, copy_nodes(start_node->next)};
    return result;
  } else {
    return nullptr;
  }
}

void ListLinkedSingle::delete_list(Node *start_node) {
  if (start_node != nullptr) {
    delete_list(start_node->next);
    delete start_node;
  }
}

void ListLinkedSingle::push_back(const int &elem) {
  Node *new_node = new Node{elem, nullptr};
  last_node()->next = new_node;
}

void ListLinkedSingle::pop_back() {
  assert(head->next != nullptr);
  Node *previous = head;
  Node *curent = head->next;

  while (curent->next != nullptr) {
    previous = curent;
    curent = curent->next;
  }

  delete curent;
  previous->next = nullptr;
}

int ListLinkedSingle::size() const {
  int num_nodes = 0;

  Node *curent = head->next;
  while (curent != nullptr) {
    num_nodes++;
    curent = curent->next;
  }

  return num_nodes;
}

ListLinkedSingle::Node *ListLinkedSingle::last_node() const {
  Node *curent = head;
  while (curent->next != nullptr) {
    curent = curent->next;
  }
  return curent;
}

ListLinkedSingle::Node *ListLinkedSingle::nth_node(int n) const {
  assert(0 <= n);
  int curent_index = 0;
  Node *curent = head->next;

  while (curent_index < n && curent != nullptr) {
    curent_index++;
    curent = curent->next;
  }

  return curent;
}

void ListLinkedSingle::display(std::ostream &out) const {
  out << "[";
  if (head->next != nullptr) {
    out << head->next->value;
    Node *curent = head->next->next;
    while (curent != nullptr) {
      out << ", " << curent->value;
      curent = curent->next;
    }
  }
  out << "]";
}


// Implementa aquí la función pedida
/*void ListLinkedSingle::intersect(const ListLinkedSingle &other) {
  // ...
  for (int i = 0; i < other.size(); i++)
  {
    if(this->front() == other.nth_node(i)->value) this->pop_front();
  }
  
} pq nunca se puede hacer asi si ya hay malditas funciones!!! q si q hay un sobrecosto y no es tan eficiente en fin q los ricos pierdan dineros y recursos 
 lo unico es q igual gasta mas agua entonces eso regular pero es q voy a tener q hacerlo usando el interior de las funciones en plan pq ya esta hecho
 */
void ListLinkedSingle::intersect(const ListLinkedSingle &other) {
  Node *prev = head;
  Node *cur = head->next;
  Node *o = other.head->next;
  while (cur != nullptr) {
    if (o == nullptr) { // Si other se acaba, eliminamos el resto de this
      while (cur != nullptr) { //avanzamos cur y reordenamos punteros
        Node *tmp = cur;
        cur = cur->next;
        delete tmp;
      }
      prev->next = nullptr;
      return;
    }

    if (cur->value == o->value) { //coinciden values conservamos nodo en this y avanzamos
      prev = cur;
      cur = cur->next;
      o = o->next;
    }
    else if (cur->value < o->value) { //eliminar cur (no está en other) avanzando la lista y reord punteros
      Node *tmp = cur;
      prev->next = cur->next;
      cur = cur->next;
      delete tmp;
    }
    else { //cur->value > o->value avanzar en other
      o = o->next;
    }
  }
}


using namespace std;


// Función para tratar un caso de prueba
void tratar_caso() {
  ListLinkedSingle xs, zs;
  int N, M, x;

  cin >> N;

  for (int i = 0; i < N; i++) {
    cin >> x;
    xs.push_back(x);
  }

  cin >> M;
  for (int i = 0; i < M; i++) {
    cin >> x;
    zs.push_back(x);
  }

  xs.intersect(zs);
  xs.display();
  cout << '\n';

}

int main() {
    int num_casos;
    cin >> num_casos;

    for (int i = 0; i < num_casos; i++) {
        tratar_caso();
    }

    return 0;
}
