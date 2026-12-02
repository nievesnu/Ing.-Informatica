// El método count_interval
// ------------------------
// Estructuras de datos

#include <iostream>
#include <cassert>

template <typename T> class SetTree {
public:
  SetTree() : root_node(nullptr), num_elems(0) {}
  SetTree(const SetTree &other)
      : num_elems(other.num_elems), root_node(copy_nodes(other.root_node)) {}
  ~SetTree() { delete_nodes(root_node); }

  void insert(const T &elem) {
    auto [new_root, inserted] = insert(root_node, elem);
    root_node = new_root;
    if (inserted) {
      num_elems++;
    }
  }

  bool contains(const T &elem) const { return search(root_node, elem); }

  void erase(const T &elem) {
    auto [new_root, removed] = erase(root_node, elem);
    root_node = new_root;
    if (removed) {
      num_elems--;
    }
  }

  int size() const { return num_elems; }
  bool empty() const { return num_elems == 0; }

  SetTree &operator=(const SetTree &other) {
    if (this != &other) {
      num_elems = other.num_elems;
      delete_nodes(root_node);
      root_node = copy_nodes(other.root_node);
    }
    return *this;
  }

  void display(std::ostream &out) const {
    out << "{";
    display(root_node, out);
    out << "}";
  }
  
  // Nuevo método a implementar. La implementación se encuentra más adelante.
  int count_interval(const T &lower, const T &upper) const;

private:
  struct Node {
    T elem;
    Node *left, *right;

    Node(Node *left, const T &elem, Node *right)
        : left(left), elem(elem), right(right) {}
  };

  Node *root_node;
  int num_elems;
  //metodo auxiliar
  static int count_interval(const Node *root, const T &lower, const T &upper);

  static Node *copy_nodes(const Node *node) {
    if (node == nullptr) {
      return nullptr;
    } else {
      return new Node(copy_nodes(node->left), node->elem,
                      copy_nodes(node->right));
    }
  }

  static void delete_nodes(const Node *node) {
    if (node != nullptr) {
      delete_nodes(node->left);
      delete_nodes(node->right);
      delete node;
    }
  }

  static std::pair<Node *, bool> insert(Node *root, const T &elem) {
    if (root == nullptr) {
      return {new Node(nullptr, elem, nullptr), true};
    } else if (elem < root->elem) {
      auto [new_root_left, inserted] = insert(root->left, elem);
      root->left = new_root_left;
      return {root, inserted};
    } else if (root->elem < elem) {
      auto [new_root_right, inserted] = insert(root->right, elem);
      root->right = new_root_right;
      return {root, inserted};
    } else {
      return {root, false};
    }
  }

  static bool search(const Node *root, const T &elem) {
    if (root == nullptr) {
      return false;
    } else if (elem == root->elem) {
      return true;
    } else if (elem < root->elem) {
      return search(root->left, elem);
    } else {
      return search(root->right, elem);
    }
  }

  static std::pair<Node *, bool> erase(Node *root, const T &elem) {
    if (root == nullptr) {
      return {root, false};
    } else if (elem < root->elem) {
      auto [new_root_left, erased] = erase(root->left, elem);
      root->left = new_root_left;
      return {root, erased};
    } else if (root->elem < elem) {
      auto [new_root_right, erased] = erase(root->right, elem);
      root->right = new_root_right;
      return {root, erased};
    } else {
      return {remove_root(root), true};
    }
  }

  static Node *remove_root(Node *root) {
    Node *left_child = root->left, *right_child = root->right;
    delete root;
    if (left_child == nullptr && right_child == nullptr) {
      return nullptr;
    } else if (left_child == nullptr) {
      return right_child;
    } else if (right_child == nullptr) {
      return left_child;
    } else {
      auto [lowest, new_right_root] = remove_lowest(right_child);
      lowest->left = left_child;
      lowest->right = new_right_root;
      return lowest;
    }
  }

  static std::pair<Node *, Node *> remove_lowest(Node *root) {
    assert(root != nullptr);
    if (root->left == nullptr) {
      return {root, root->right};
    } else {
      auto [removed_node, new_root_left] = remove_lowest(root->left);
      root->left = new_root_left;
      return {removed_node, root};
    }
  }

  static void display(Node *root, std::ostream &out) {
    if (root != nullptr) {
      if (root->left != nullptr) {
        display(root->left, out);
        out << ", ";
      }
      out << root->elem;
      if (root->right != nullptr) {
        out << ", ";
        display(root->right, out);
      }
    }
  }
};

template <typename T>
std::ostream &operator<<(std::ostream &out, const SetTree<T> &set) {
  set.display(out);
  return out;
}


using namespace std;

// Implementa a continuación el método pedido
// ¡No te olvides de indicar el coste!

/*
 *Peor caso: O(N), donde N es el número de elementos en el árbol. Esto ocurre si el intervalo [lower, upper] obliga a visitar todos los nodos
 *Caso promedio (árbol equilibrado): O(log N + K), donde K es el número de elementos que caen dentro  del intervalo. 
 *O(H) en memoria dinámica (pila de llamadas de la recursión), donde H es la altura del árbol.
 * En el peor caso (árbol degenerado/lista) es O(N), y en el mejor/promedio (árbol equilibrado) es O(log N).
 */
template <typename T>
int SetTree<T>::count_interval(const T &lower, const T &upper) const {
  return count_interval(root_node, lower, upper);
}

template <typename T>
int SetTree<T>::count_interval(const Node *root, const T &lower, const T &upper) {
  if (root == nullptr) return 0;

  int count = 0;

  if (!(root->elem < lower) && !(upper < root->elem)) {   //si el elemento actual está dentro del intervalo cerrado [lower, upper]
    count = 1;
  }

  if (lower < root->elem) {   //Poda Izquierda: vamos a la izquierda si el límite inferior es menor que el elemento actual
    count += count_interval(root->left, lower, upper);
  }

  if (root->elem < upper) {  //Poda Derecha: vamos a la derecha si el elemento actual es menor que el límite superior
    count += count_interval(root->right, lower, upper);
  }

  return count; 
}

// 
// Si necesitas métodos auxiliares privados, puedes poner su cabecera en la
// definición de la clase SetTree (aunque esté fuera de las etiquetas <answer>..</answer>)
// pero su implementación ha de estar aquí
//

// ... Métodos auxiliares ...


// 
// Implementa a continuación la función que trata un caso de prueba.
//

bool tratar_caso() {
  // Leemos los dos primeros números.
  int num_elems, num_consultas;
  cin >> num_elems >> num_consultas;
  if (cin.eof()) {
    return false;
  }

  // Continuar aquí...
  
  SetTree<int> s;
  for (int i = 0; i < num_elems; ++i) {
    int valor;
    cin >> valor;
    s.insert(valor);
  }

  for (int i = 0; i < num_consultas; ++i) {
    int lower, upper;
    cin >> lower >> upper;
    cout << s.count_interval(lower, upper) << "\n";
  }

  cout << "---\n";
  
  return true;
}


int main() {  
  while (tratar_caso()) {  }

  return 0;
}
