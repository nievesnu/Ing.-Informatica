/*De󰎓nimos un camino en un árbol binario como una secuencia de nodos n1n2. . . nk sin repeticiones (por
cada nodo del árbol se pasa como mucho una vez) tal que para todo par de nodos consecutivos ni
ni+1 (1 ≤ i < k) uno de ellos siempre es padre del otro (ni es padre de ni+1 o ni+1 es padre de ni). 
Definimos la longitud de un camino n1n2. . . nk como el número de nodos q*/

// Diámetro de un árbol binario
// ----------------------------
// Estructuras de datos


#include <iostream>
#include <cassert>
#include <memory>
#include <utility>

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


// Define las funciones auxiliares que sean necesarias

template <class T>
pair <int, int> diametroAux(const BinTree<T> &tree) {
    if (tree.empty()) {
        return {0, 0};
    }

    auto izq = diametroAux(tree.left());
    auto der = diametroAux(tree.right());

    int altura = 1 + max(izq.first, der.first);
    int diametro = max(max(izq.second, der.second), 1 + izq.first + der.first);

    return {altura, diametro};
}

template <class T>
int diametro(const BinTree<T> &tree) {
    return diametroAux(tree).second;
}

void tratar_caso() {
  BinTree<char> t = read_tree<char>(cin);
  cout << diametro(t) << "\n";
}

int main() {
  // La entrada comienza por el número de casos de prueba
  int num_casos;
  cin >> num_casos;

  // Ejecutamos tratar_caso() tantas veces como el primer número leído
  for (int i = 0; i < num_casos; i++) {
    tratar_caso();
  }

  return 0;
}