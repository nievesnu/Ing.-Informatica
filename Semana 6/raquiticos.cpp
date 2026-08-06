// Árboles raquíticos
// --------------------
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


// Implementa las funciones recursivas que sean necesarias

/*pair<string,int> raq_aux(const BinTree<T> &t){ // (es_raquitico, altura)
    if (t.empty()) return {true, 0};

    auto [raq_izq, a_izq] = raq_aux(t.left());
    auto [raq_der, a_der] = raq_aux(t.right());

    int altura = 1 + max(a_izq, a_der);
    bool equilibrado = abs(a_izq - a_der) <= 1;

    bool raq = equilibrado && raq_izq && raq_der &&
               ( (a_izq == a_der + 1) ||
                 (a_der == a_izq + 1) ||
                 (a_izq == 0 && a_der == 0) ); // hoja

    return {raq, altura};
}*/
template <typename T>
pair<string, int>queso(const BinTree<T> &t){
    if (t.empty()) return {"RAQUITICO", 0};

    auto [tipo_iz, a_izq] = queso(t.left());
    auto [tipo_der, a_der] = queso(t.right());
    
    if (tipo_iz == "NADA" || tipo_der == "NADA") return {"NADA", 0};

    bool eq = abs(a_izq - a_der) <= 1;
    int altura = 1 + max(a_izq, a_der);

    if(!eq) return {"NADA", 0};

    if (tipo_iz == "RAQUITICO" && tipo_der == "RAQUITICO" && 
        (abs(a_izq - a_der) == 1 || (a_izq == 0 && a_der == 0))) {
        return {"RAQUITICO", altura};
    }

    return {"EQUILIBRADO", altura};
}

void tratar_caso() {
  // Introduce aquí el código para tratar un caso de prueba.

  BinTree<char> t = read_tree<char>(cin);
  auto [resultado, altura] = queso(t);
  cout << resultado << "\n";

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