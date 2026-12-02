#include <cassert>
#include <iostream>
#include <memory>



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
pair<bool, int> es_zurdo_aux(const BinTree<T> &t) {
  if (t.empty()) {
    return {true, 0};
  } else if (t.left().empty() && t.right().empty()) {
    return {true, 1};
  } else {
    auto [zurdo_iz, num_nodos_iz] = es_zurdo_aux(t.left());
    auto [zurdo_dr, num_nodos_dr] = es_zurdo_aux(t.right());
    return {zurdo_iz && zurdo_dr && num_nodos_iz > num_nodos_dr,
	    num_nodos_iz + num_nodos_dr + 1};
  }
}

template <typename T>
bool es_zurdo(const BinTree<T> &t) {
  return es_zurdo_aux(t).first;
}

template <class T>
int altura(const BinTree<T> &t) {
  if (tree.empty()) return 0;

  int hi = altura(t.left());
  int hd = altura(t.right());

  return 1 + max(hi, hd);
}

template<typename T>
bool es_completo_aux(const BinTree<T> &t, int nivel, int h) {
  if (t.empty()) return true;

  //mirar si es hoja 
  if (t.left().empty() && t.right().empty()) return nivel == h;

  //si solo tiene un hijo no es completo 
  if (t.left().empty() || t.right().empty()) return false;

  return (es_completo_aux(t.left(), nivel+1, h) && es_completo_aux(t.right(), nivel+1, h));  
}

template<typename T>
bool es_completo(const BinTree<T> &t) {
   int h = altura(t);
  return (es_completo_aux(t, 1, h));
}

template <class T>
pair <int, int> diametroAux(const BinTree<T> &tree) {
    if (tree.empty()) {
        return {0, 0};
    }

    auto izq = diametroAux(tree.left());
    auto der = diametroAux(tree.right());

    int altura = 1 + max(izq.first, der.first);
    int diametro = max(max(izq.second, der.second), 1 + zq.first + der.first);

    return {altura, diametro};
}

template <class T>
int diametro(const BinTree<T> &tree) {
    return diametroAux(tree).second;
}

template<typename T>
pair<int, int> excursionistas(const BinTree<T> &t) {
  if (arbol.empty()) return {0, 0};
  else {
  auto [num_equipos_iz, max_rescates_iz] = excursionistas(arbol.left());
  auto [num_equipos_dr, max_rescates_dr] = excursionistas(arbol.right());

    if (num_equipos_iz == 0 && num_equipos_dr == 0) {
      if (arbol.root() == 0) return {0, 0};
      else return {1, arbol.root()};
    else return { num_equipos_iz + num_equipos_dr,
                max(max_rescates_iz, max_rescates_dr) + arbol.root()
              };
    }
  }
}

void tratar_caso() {
  BinTree<char> t = read_tree<char>(cin);
  cout << (es_zurdo(t) ? "SI" : "NO") << "\n";  
}

int main() {
  int num_casos;
  cin >> num_casos;
  for (int i = 0; i < num_casos; i++) {
    tratar_caso();
  }
}