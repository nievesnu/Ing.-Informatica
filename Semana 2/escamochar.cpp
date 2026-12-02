// Escamochar una lista
// --------------------
// Estructuras de datos

#include <iostream>
#include <cassert>
#include <fstream>

using namespace std;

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

  void push_front(int elem) {
    Node *new_node = new Node { elem, head };
    head = new_node;
  }

  void push_back(int elem);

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
  

  void display(std::ostream &out) const;
  void display() const {
    display(std::cout);
  }

  // Declaración del método. Impleméntalo antes de la
  // función tratar_caso()
  void escamochar(ListLinkedSingle &dest);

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

void ListLinkedSingle::push_back(int elem) {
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

int ListLinkedSingle::size() const {
  int num_nodes = 0;

  Node *current = head;
  while (current != nullptr) {
    num_nodes++;
    current = current->next;
  }

  return num_nodes;
}


ListLinkedSingle::Node * ListLinkedSingle::last_node() const {
  assert (head != nullptr);
  Node *current = head;
  while (current->next != nullptr) {
    current = current->next;
  }
  return current;
}

ListLinkedSingle::Node * ListLinkedSingle::nth_node(int n) const {
  assert (0 <= n);
  int current_index = 0;
  Node *current = head;

  while (current_index < n && current != nullptr) {
    current_index++;
    current = current->next;
  }

  return current;
}

void ListLinkedSingle::display(std::ostream &out) const {
  out << "[";
  if (head != nullptr) {
    out << head->value;
    Node *current = head->next;
    while (current != nullptr) {
      out << ", " << current->value;
      current = current->next;
    }
  }
  out << "]";
}

//---------------------------------------------------------------
// Modificar a partir de aquí
// --------------------------------------------------------------


// ¡No olvides indicar el coste del método!
//el coste es o(n) siendo n los elementos de la lista original 
void ListLinkedSingle::escamochar(ListLinkedSingle &dest) {
  if (head == nullptr) return; //lista vacia

  dest.head = nullptr; //cabeza destino vacia 
  Node* dest_tail = nullptr; //puntero al final de destino para nodos ultimos y no recorrer la lista dos veces asi reducir costo de on a o1

  while (head != nullptr && head->value < 0) { //mientras lista no vacia y valor primero negativo
    Node* primero = head; //puntero al primer elemento q sabemos q es negativo
    head = head->next; //apuntamos la cabeza al siguiente

    primero->next = nullptr; // el siguiente a primero lo apuntamos a nada

    if (dest.head == nullptr) { //si la cabeza es vacia
      dest.head = primero; //insertamos el primero al ppio
      dest_tail = primero; //apuntamos el ult tambn pq solo hay 1 nodo
    } else { //si dest no es vacio
      dest_tail->next = primero; //lo metemos al siguiente de la cola 
      dest_tail = primero; //actualizamos el ult de la cola con el ult valor negativo insertado
    }
  }

  if (head == nullptr) return; //si se ha vaciado la lista p.e. dos nums negativos 

  Node* current = head; //nuevo nodo a la cabeza
  Node* ultimo = nullptr;

  while (current != nullptr) { //miramos q current no sea el ultimo 
    if (current->value >= 0) { //current positivo avanzamos
      ultimo = current;
    }
    current = current->next;
  } //aqui se ha encontrado con un negativo

  Node* quitado= ultimo->next;
  ultimo->next = nullptr;

  if(quitado != nullptr){
    if (dest.head == nullptr)
    {
      dest.head = quitado;
    }else{
      dest_tail->next = quitado;
    }
  }
}

void tratar_caso() {
  // Introduce aquí el código para tratar un caso de prueba.
  int N;
  cin >> N;

  ListLinkedSingle lista;
  ListLinkedSingle dest;

  for (int i = 0; i < N; i++) {
    int x;
    cin >> x;
    lista.push_front(x);
  }

  lista.escamochar(dest);

  lista.display();
  cout << '\n';

  dest.display();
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
