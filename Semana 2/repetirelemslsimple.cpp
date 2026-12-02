// Repetir elementos de una lista
// ------------------------------
// Estructuras de datos

#include <iostream>
#include <string>
#include <cassert>

using namespace std;

// Implementación del TAD lista utilizando listas enlazadas simples.

class ListLinkedSingle {
private:
  struct Node {
    int value;
    Node *next;
  };

public:
  ListLinkedSingle(): head(nullptr) { }
  ~ListLinkedSingle() {
    delete_list(head);
  }

  ListLinkedSingle(const ListLinkedSingle &other)
    : head(copy_nodes(other.head)) { }

  void push_front(const int &elem) {
    Node *new_node = new Node { elem, head };
    head = new_node;
  }

  void push_back(const int &elem);

  void pop_front() {
    assert (head != nullptr);
    Node *old_head = head;
    head = head->next;
    delete old_head;
  }

  void pop_back();

  int size() const;

  bool empty() const {
    return head == nullptr;
  };
  
  const int & front() const {
    assert (head != nullptr);
    return head->value;
  }

  int & front() {
    assert (head != nullptr);
    return head->value;
  }

  const int & back() const {
    return last_node()->value;
  }

  int & back() {
    return last_node()->value;
  }
  
  const int & at(int index) const {
    Node *result_node = nth_node(index);
    assert (result_node != nullptr);
    return result_node->value;
  }

  int & at(int index) {
    Node *result_node = nth_node(index);
    assert (result_node != nullptr);
    return result_node->value;
  }

  // La función está declarada aquí, pero se implementa
  // más abajo
  void replicate(const ListLinkedSingle &ys);

  void display(std::ostream &out) const;
  void display() const {
    display(std::cout);
  }

private:
  Node *head;

  void delete_list(Node *start_node);
  Node *last_node() const;
  Node *nth_node(int n) const;
  Node *copy_nodes(Node *start_node) const;

};

ListLinkedSingle::Node * ListLinkedSingle::copy_nodes(Node *start_node) const {
  if (start_node != nullptr) {
    Node *result = new Node { start_node->value, copy_nodes(start_node->next) };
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
  Node *new_node = new Node { elem, nullptr };
  if (head == nullptr) {
    head = new_node;
  } else {
    last_node()->next = new_node;
  }
}

void ListLinkedSingle::pop_back() {
  assert (head != nullptr);
  if (head->next == nullptr) {
    delete head;
    head = nullptr;
  } else {
    Node *curious = head;
    Node *sigrent = head->next;

    while (sigrent->next != nullptr) {
      curious = sigrent;
      sigrent = sigrent->next;
    }

    delete sigrent;
    curious->next = nullptr;
  }
}

int ListLinkedSingle::size() const {
  int num_nodes = 0;

  Node *sigrent = head;
  while (sigrent != nullptr) {
    num_nodes++;
    sigrent = sigrent->next;
  }

  return num_nodes;
}


ListLinkedSingle::Node * ListLinkedSingle::last_node() const {
  assert (head != nullptr);
  Node *sigrent = head;
  while (sigrent->next != nullptr) {
    sigrent = sigrent->next;
  }
  return sigrent;
}

ListLinkedSingle::Node * ListLinkedSingle::nth_node(int n) const {
  assert (0 <= n);
  int sigrent_index = 0;
  Node *sigrent = head;

  while (sigrent_index < n && sigrent != nullptr) {
    sigrent_index++;
    sigrent = sigrent->next;
  }

  return sigrent;
}

void ListLinkedSingle::display(std::ostream &out) const {
  out << "[";
  if (head != nullptr) {
    out << head->value;
    Node *sigrent = head->next;
    while (sigrent != nullptr) {
      out << ", " << sigrent->value;
      sigrent = sigrent->next;
    }
  }
  out << "]";
}


// Implementa aquí la función pedida. No olvides indicar el coste.
void ListLinkedSingle::replicate(const ListLinkedSingle &ys) { //oportunidad perdida de llamar a la fuinciom replicante
  Node *cur = head;
  Node *mult = ys.head;
  Node *newHead = nullptr;
  Node *tail = nullptr;

  while (cur != nullptr && mult != nullptr) {

    Node *nextCur = cur->next; //guardamos next

    if (mult->value > 0) {

      if (newHead == nullptr) {
        newHead = cur;
      } else {
        tail->next = cur;
      }
      tail = cur;
      for (int i = 1; i < mult->value; i++) {
        Node *copy = new Node{cur->value, nullptr};
        tail->next = copy;
        tail = copy;
      }
    } else delete cur;

    cur = nextCur;
    mult = mult->next;
  }
  
  if (tail != nullptr) {
    tail->next = nullptr;
  }

  head = newHead;
}


void tratar_caso() {
  // Escribe aquí el código para tratar UN caso de prueba
  int N;
  cin >> N;

  ListLinkedSingle xs, ys;
  int x;

  // Leer xs (vienen al revés)
  for (int i = 0; i < N; i++) {
    cin >> x;
    xs.push_front(x);
  }

  // Leer ys (también vienen al revés)
  for (int i = 0; i < N; i++) {
    cin >> x;
    ys.push_front(x);
  }

  // Aplicar replicate
  xs.replicate(ys);

  // Mostrar resultado
  xs.display();
  cout << '\n';
}



int main() {
  // El primer dato leído indica el número de casos de prueba
  int num_casos;
  cin >> num_casos;

  // Llamamos a tratar_caso tantas veces como indica num_caso
  for (int i = 0; i < num_casos; i++) {
    tratar_caso();
  }
  return 0;
}


