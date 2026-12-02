// Reconstruir un árbol binario
// ----------------------------
// Estructuras de datos


#include <iostream>
#include <cassert>
#include <memory>
#include <utility>
#include <vector>
#include <queue>
#include <stack>

// TAD de árboles binarios de búsqueda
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

  template <typename U> void inorder(U func) const { inorder(root_node, func); }

  template <typename U> void postorder(U func) const {
    postorder(root_node, func);
  }

  template <typename U> void levelorder(U func) const;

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

  template <typename U> static void preorder(const NodePointer &node, U func);

  template <typename U> static void inorder(const NodePointer &node, U func);

  template <typename U> static void postorder(const NodePointer &node, U func);
};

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
void BinTree<T>::inorder(const NodePointer &node, U func) {
  if (node != nullptr) {
    inorder(node->left, func);
    func(node->elem);
    inorder(node->right, func);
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

using namespace std;


// Define las funciones auxiliares que creas necesarias
BinTree<int> reconstruir_aux(vector<int> const& preorden, int pre_ini, int pre_fin, vector<int> const& inorden, int in_ini, int in_fin){
  if (pre_ini > pre_fin || in_ini > in_fin) return BinTree<int>();
  int raiz = preorden[pre_ini];
  int i = in_ini;
  while (i <= in_fin && inorden[i] != raiz) {
    i++;
  }
  //i es la raiz del preorden sacada de la posicion del inorder para dividir la izq de i y derecha de i
  int tam_izq = i - in_ini;

  BinTree<int> izq = reconstruir_aux(preorden, pre_ini + 1, pre_ini + tam_izq, inorden, in_ini, i - 1);                               
  BinTree<int> der = reconstruir_aux(preorden, pre_ini + tam_izq + 1, pre_fin, inorden, i + 1, in_fin);

  return BinTree<int>(izq, raiz, der);
}

BinTree<int> reconstruir(vector<int> const& preorden, vector<int> const& inorden) {
  if (preorden.empty()) return BinTree<int>();
  return reconstruir_aux(preorden, 0, preorden.size() - 1, inorden, 0, inorden.size() - 1);
}

// Función que trata un caso de prueba
bool tratar_caso() {
  int num_elems;
  cin >> num_elems;

  if (cin.eof()) return false;

  vector<int> preorden, inorden;

  for (int i = 0; i < num_elems; i++) {
    int x; cin >> x;
    preorden.push_back(x);
  }

  for (int i = 0; i < num_elems; i++) {
    int x; cin >> x;
    inorden.push_back(x);
  }

  cout << reconstruir(preorden, inorden) << "\n";

  return true;
}


int main() {

  // Ejecutamos tratar_caso() mientras haya casos de prueba
  while (tratar_caso()) { }

  return 0;
}

