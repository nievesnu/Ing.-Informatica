// Sumar a un elemento de una lista ordenada
// -----------------------------------------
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
  
  
  // Nuevo método
  // Se implementa más abajo
  void add_to(int index, int val);
  

private:
  Node *head;
  int num_elems;

  Node *nth_node(int n) const;
  void delete_nodes();
  void copy_nodes_from(const ListLinkedDouble &other);
  
  // Nuevos métodos
  // Se implementan más abajo
  static void attach(Node *node, Node *before);  
  static void detach(Node *node);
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


// coste es o(1) es constante solo accede a la lista no la recorre
void ListLinkedDouble::attach(Node *node, Node *before) {
  // Implementar
  before->prev->next = node;
  node->prev = before->prev;
  node->next = before;
  before->prev = node;
  //num_elems++; 
}

// coste es o(1) es constante solo accede a la lista no la recorre
void ListLinkedDouble::detach(Node *node) {
  // Implementar
  node->prev->next = node->next;
  node->next->prev = node->prev;
  //num_elems--;
}


//  coste es o(n) es decir, lineal pq recorre la lista en el peor caso en el  while
void ListLinkedDouble::add_to(int index, int val) {
  // Implementar
  assert(0 <= index && index < num_elems);
  Node *node = nth_node(index); //buscamos el nodo
  node->value += val; //sumamos el valor 
  //if (num_elems <= 1) return;
  //hay q reordenar la maldita lista de las naricas
  //creo un nodo lo inicializo a head next y lo uso para comparar los valores
  //hay q sacar el nodo antes 
  detach(node);
  Node* current = head->next;
  while(current != head && current->value < node->value){
    current = current->next;    
  }
  attach(node, current);
}

bool tratar_caso() {
    int N, i, m;
    cin >> N >> i >> m;

    if (N == 0 && i == 0 && m == 0) return false;

    ListLinkedDouble l;

    for (int k = 0; k < N; ++k) {
        int x;
        cin >> x;
        l.push_back(x);
    }

    l.add_to(i, m);

    cout << l << "\n";

    return true;
}



int main() {
  while(tratar_caso()) { }

  return 0;
}
