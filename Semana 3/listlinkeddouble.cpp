// https://godbolt.org/z/ve9eM9
/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ---------------------------------------------------
 *              Manuel Montenegro Montes
 *              Facultad de Informática
 *         Universidad Complutense de Madrid
 * ---------------------------------------------------
 */

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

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

  void display() const { display(std::cout); }

  //Concatenar dos listas doblemente enlazadas circulares con nodo fantasma
  void append(ListLinkedDouble &other) {
    this->head->prev->next = other.head->next;
    other.head->prev->next = this->head;
    other.head->next->prev = this->head->prev;
    this->head->prev = other.head->prev;
    //actualizamos num elems de las listas
    this->num_elems += other.num_elems;
    other.head->next = other.head;
    other.head->prev = other.head;
    other.num_elems = 0;
}

//Dividir una lista doblemente enlazada circular
ListLinkedDouble split(int i) {
    ListLinkedDouble result;
    Node *current =  this->nth_node(i);

    assert(0 <= i <= size());

    current->prev->next = this->head;
    Node *last = head->prev;
    last->next = result.head;
    current->prev = result.head; 
    result.head->next = current;
    result.head->prev = last;
    result.num_elems = this->num_elems - i;
    this->num_elems = i;
    return result;
    
  }

  //Entramar dos listas doblemente enlazadas circulares
  void zip(ListLinkedDouble &other) {
    Node *current = head->next;
    while (current != head)
    {
        Node *target = other.head->next;
        detach(target);
        attach(target, current);
        current = current->next->next;
    }
    
  }

  void dedup() {
    Node *current = head;
    int cont = 0;
    while (cont != size())
    {
        if (current->value == current->next->value)
        {
            detach(current->next);

            //current->next = current->next->next;
            //current->next->next->prev = current;
            
            this->num_elems--;
        }
        current = current->next;
        cont++;
    }
        
  }

private:
  Node *head;
  int num_elems;

  void detach(Node *n){
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->prev = nullptr;
    n->next = nullptr;
  }

  //Inserta n despues de position
  void attach(Node *n, Node *position){
    n->next = position->next;
    n->prev = position;
    position->next->prev = n;
    position->next = n;
  }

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

ListLinkedDouble to_list(const std::vector<int> &v) {
  ListLinkedDouble result;
  for (int i = 0; i < v.size(); i++) {
    result.push_back(std::to_string(v[i]));
  }
  return result;
}

int main() {
  // ------------------------------
  // Ejemplo de append
  // ------------------------------
  ListLinkedDouble l1 = to_list({10, 20, 30});
  ListLinkedDouble l2 = to_list({4, 7, 9, 14, 15});

  l1.append(l2);

  std::cout << "APPEND:" << std::endl;
  std::cout << l1 << std::endl;
  std::cout << l2 << std::endl;

  // ------------------------------
  // Ejemplo de split
  // ------------------------------

  ListLinkedDouble l3 = to_list({4, 6, 1, 3, 5, 6, 7});

  ListLinkedDouble l4 = l3.split(4);

  std::cout << "SPLIT:" << std::endl;
  std::cout << l3 << std::endl;
  std::cout << l4 << std::endl;
  
  // ------------------------------
  // Ejemplo de zip
  // ------------------------------

  ListLinkedDouble l5 = to_list({10, 20, 30});
  ListLinkedDouble l6 = to_list({15, 25, 35});

  l5.zip(l6);

  std::cout << "ZIP:" << std::endl;
  std::cout << l5 << std::endl;

  // ------------------------------
  // Ejemplo de dedup
  // ------------------------------
  ListLinkedDouble l7 = to_list({1, 2, 2, 3, 3, 3, 4, 5, 5, 6, 6});
  l7.dedup();

  std::cout << "DEDUP:" << std::endl;
  std::cout << l7 << std::endl;

  return 0;
}