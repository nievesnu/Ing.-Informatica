// Árboles mellados
// ----------------
// Estructuras de datos

// Añade los #include que necesites
#include <iostream>
#include <fstream>
#include <cassert>
#include <memory>
#include <utility>  // Para la clase pair
#include <tuple>    // Para la clase tuple

using namespace std;

/*
  Implementación de árboles binarios vista en clase
*/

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


// Implementa la función pedida a continuación e indica y justifica su coste.
// Puedes definir las funciones auxiliares que sean necesarias. Para cada una
// de ellas, indica y justifica su coste.
template <typename T>
int altura(BinTree<T> t){
    if (t.empty()) return 0;
    return 1 + max(altura(t.left()), altura(t.right()));
}

template <typename T>
tuple<int, bool, bool> aux(const BinTree<T> &t, int alt_max, int alt_actual){//mella bool mella pegada a la izq, bool mella pegada a la der
    if (t.empty()) {
        if (alt_actual == alt_max){
            return {1, true, true};
        } else {
            return {0, false, false};
        }
    }

    if (alt_actual == alt_max) {
        return {0, false, false};
    }

    auto [izq, mii, mid] = aux(t.left(), alt_max, alt_actual +1);
    auto [der, mdi, mdd] = aux(t.right(), alt_max, alt_actual +1);

    int mellas = izq + der;

    if (mid && mdi) {
        mellas--;
    }
    
    return {mellas, mii, mdd};
}

template <typename T>
int num_mellas(const BinTree<T> &t) {
  // Implementar
    if (t.empty()) return 0;
    
    int alt_max = altura(t);
    if (alt_max <= 1) return 0; 

    auto [mellas, borde_izq, borde_der] = aux(t, alt_max, 1);
    
    return mellas;
}

// Función para tratar UN caso de prueba.
void tratar_caso() {
  BinTree<char> t = read_tree<char>(cin);
  cout << num_mellas(t) << "\n";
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