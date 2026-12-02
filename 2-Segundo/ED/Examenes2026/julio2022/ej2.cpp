/*
 * ---------------------------------------------------------------
 *                 ESTRUCTURAS DE DATOS - EXAMEN FINAL
 *                   CONVOCATORIA EXTRAORDINARIA
 * ---------------------------------------------------------------
 *                            Ejercicio 2
 * ---------------------------------------------------------------
 *
 * IMPORTANTE: Para realizar este ejercicio solo es necesario
 * modificar el código contenido entre las etiquetas <answer>
 * y </answer>. Toda modificación fuera de esas etiquetas no se
 * tendrá en cuenta para la corrección.
 *
 * ---------------------------------------------------------------
 */
 

//@ <answer>

// Nombre y apellidos: ________________________________________  

//@ </answer>
 
#include <iostream>
#include <fstream>
#include <cassert>
#include <iterator>
#include <memory>
#include <queue>
#include <stack>

using namespace std;

/*
 * Implementación del TAD Árbol binario
 */

template <class T> class BinTree {

private:
  struct TreeNode;
  using NodePointer = std::shared_ptr<TreeNode>;

public:
  BinTree() : root_node(nullptr) {}

  BinTree(const T &elem)
      : root_node(std::make_shared<TreeNode>(nullptr, elem, nullptr)) {}

  BinTree(const BinTree &left, const T &elem, const BinTree &right)
      : root_node(std::make_shared<TreeNode>(left.root_node, elem,
                                             right.root_node)) {}

  bool empty() const { return root_node == nullptr; }

  const T &root() const {
    assert(root_node != nullptr);
    return root_node->elem;
  }

  BinTree left() const {
    assert(root_node != nullptr);
    BinTree result;
    result.root_node = root_node->left;
    return result;
  }

  BinTree right() const {
    assert(root_node != nullptr);
    BinTree result;
    result.root_node = root_node->right;
    return result;
  }

  void display(std::ostream &out) const { display_node(root_node, out); }

  template <typename U> void preorder(U func) const {
    preorder(root_node, func);
  }

  template <typename U> void inorder(U func) const {
    std::stack<NodePointer> st;

    descend_and_push(root_node, st);

    while (!st.empty()) {
      NodePointer current = st.top();
      st.pop();

      func(current->elem);

      descend_and_push(current->right, st);
    }
  }

  template <typename U> void postorder(U func) const {
    postorder(root_node, func);
  }

  template <typename U> void levelorder(U func) const;

  class iterator {
  public:
    const T &operator*() const {
      assert(!st.empty());
      return st.top()->elem;
    }

    const T *operator->() const { return &operator*(); }

    iterator &operator++() {
      assert(!st.empty());
      NodePointer top = st.top();
      st.pop();
      BinTree::descend_and_push(top->right, st);
      return *this;
    }

    iterator operator++(int) {
      iterator previous = *this;
      ++(*this);
      return previous;
    }

    bool operator==(const iterator &other) const { return st == other.st; }

    bool operator!=(const iterator &other) const {
      return !this->operator==(other);
    }

  private:
    friend class BinTree;

    iterator() {}

    iterator(const NodePointer &root) { BinTree::descend_and_push(root, st); }

    std::stack<NodePointer> st;
  };

  iterator begin() const { return iterator(root_node); }

  iterator end() const { return iterator(); }

private:
  struct TreeNode {
    TreeNode(const NodePointer &left, const T &elem, const NodePointer &right)
        : elem(elem), left(left), right(right) {}

    T elem;
    NodePointer left, right;
  };

  NodePointer root_node;

  static void display_node(const NodePointer &root, std::ostream &out) {
    if (root == nullptr) {
      out << ".";
    } else {
      out << "(";
      display_node(root->left, out);
      out << " " << root->elem << " ";
      display_node(root->right, out);
      out << ")";
    }
  }

  static void descend_and_push(const NodePointer &node,
                               std::stack<NodePointer> &st);

  template <typename U> static void preorder(const NodePointer &node, U func);

  template <typename U> static void postorder(const NodePointer &node, U func);
};

template <typename T>
void BinTree<T>::descend_and_push(const NodePointer &node,
                                  std::stack<NodePointer> &st) {
  NodePointer current = node;
  while (current != nullptr) {
    st.push(current);
    current = current->left;
  }
}

template <typename T>
template <typename U>
void BinTree<T>::preorder(const NodePointer &node, U func) {
  if (node != nullptr) {
    func(node->elem);
    preorder(node->left, func);
    preorder(node->right, func);
  }
}

template <typename T>
template <typename U>
void BinTree<T>::postorder(const NodePointer &node, U func) {
  if (node != nullptr) {
    postorder(node->left, func);
    postorder(node->right, func);
    func(node->elem);
  }
}

template <typename T>
template <typename U>
void BinTree<T>::levelorder(U func) const {
  std::queue<NodePointer> pending;
  if (root_node != nullptr) {
    pending.push(root_node);
  }
  while (!pending.empty()) {
    NodePointer current = pending.front();
    pending.pop();
    func(current->elem);
    if (current->left != nullptr) {
      pending.push(current->left);
    }
    if (current->right != nullptr) {
      pending.push(current->right);
    }
  }
}

template <typename T>
std::ostream &operator<<(std::ostream &out, const BinTree<T> &tree) {
  tree.display(out);
  return out;
}

template <typename T> BinTree<T> read_tree(std::istream &in) {
  char c;
  in >> c;
  if (c == '.') {
    return BinTree<T>();
  } else {
    assert(c == '(');
    BinTree<T> left = read_tree<T>(in);
    T elem;
    in >> elem;
    BinTree<T> right = read_tree<T>(in);
    in >> c;
    assert(c == ')');
    BinTree<T> result(left, elem, right);
    return result;
  }
}

//@ <answer>

// -------------------------------------------------------------
// Implementa la función pedida aquí
// -------------------------------------------------------------
//
// Puedes añadir las operaciones privadas auxiliares
// que consideres necesarias. 
//
// ¡No olvides justificar el coste de la función!

//costo o(n), tiene q recorrer todos los nodos del arbol aka n por lo q el costo es lineal respecto al num de nodos
pair<BinTree<int>, int> acumula_aux(const BinTree<int> &arbol) {
    if (arbol.empty()) return {BinTree<int>(), 0};

    if (arbol.left().empty() && arbol.right().empty()) return {BinTree<int>(arbol.root()), arbol.root()};

    auto [noi, si] = acumula_aux(arbol.left());
    auto [nod, sd] = acumula_aux(arbol.right());

    int nodo = si + sd;

    BinTree<int> nuevo_arbol(noi, nodo, nod);

    // Devolvemos el árbol construido y la suma acumulada para que la use el padre
    return {nuevo_arbol, nodo};
}

//costo o(1), esta justo solo llama a la auxiliar
BinTree<int> acumula(const BinTree<int> &arbol) {
  // Implementar
  if(arbol.empty()) return BinTree<int>();
  return acumula_aux(arbol).first;
}


//---------------------------------------------------------------
// No modificar nada por debajo de esta línea
// -------------------------------------------------------------
//@ </answer>



// Función que trata un caso de prueba.
void tratar_caso() {
  auto arbol = read_tree<int>(cin);
  cout << acumula(arbol) << '\n';
}


int main() {
#ifndef DOMJUDGE
  std::ifstream in("sample2.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

 int num_casos;
  cin >> num_casos;
  
  for (int i = 0; i < num_casos; i++) {
    tratar_caso();
  }

#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif

  return 0;
}