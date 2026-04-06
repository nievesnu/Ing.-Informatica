// Elemento mínimo de un árbol
// ---------------------------
// Estructuras de datos


#include <iostream>
#include <cassert>
#include <memory>

// TAD de árboles binarios de búsqueda
template <class T> class BinTree {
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

private:
  // Las definiciones de TreeNode y NodePointer dependen recursivamente
  // la una de la otra. Por eso declaro 'struct TreeNode;' antes de NodePointer
  // para que el compilador sepa, cuando analice la definición de NodePointer,
  // que TreeNode va a ser definida más adelante.

  struct TreeNode;
  using NodePointer = std::shared_ptr<TreeNode>;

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
};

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

using namespace std;



template <typename T>
T minimo(const BinTree<T> &arbol) {
  // Implementar
  assert(!arbol.empty()); //ns como conchas es el arbol (int char string...) le obligo a no estar vacio
  if(arbol.left().empty()  && arbol.right().empty()) return arbol.root();
  
  T min_og = arbol.root(); //ahora la raiz es el minimo y todo lo comparo con ella

  if (!arbol.left().empty()) {
        T min_izq = minimo(arbol.left());
        if (min_izq < min_og) min_og = min_izq;
    }

    if (!arbol.right().empty()) {
        T min_der = minimo(arbol.right());
        if (min_der < min_og) min_og = min_der;
    }

    return min_og;
}

bool tratar_caso() {
  // Introduce aquí el código para tratar un caso de prueba. Devuelve true si
  // se ha encontrado un caso de prueba, o false si se ha encontrado con el
  // fin de fichero.

  // Tendrás que utilizar read_tree<string> o read_tree<int> en función de si la primera línea
  // leida es N o P.

  BinTree<int> t = read_tree<int>(cin);

    if (t.empty()) {
        cout << "Arbol vacio\n";
    } else {
        int min = minimo(t);
        cout << "Minimo: " << min << "\n";
    }

    return true;
}


int main() {
  // Ejecutamos tratar_caso() hasta que devuelva false
  while (tratar_caso()) { }

  return 0;
}

