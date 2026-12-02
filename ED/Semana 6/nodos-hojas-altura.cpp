// Número de nodos, hojas y altura de un árbol binario
// ---------------------------------------------------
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

    int num_nodos() const {
        return num_nodos(root_node);
    }

    int num_hojas() const {
        return num_hojas(root_node);
    }

    int altura() const {
        return altura(root_node);
    }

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

   int num_nodos(const NodePointer &nodo) const {
        if (!nodo) return 0;
        return 1 + num_nodos(nodo->left) + num_nodos(nodo->right);
    }

    int num_hojas(const NodePointer &nodo) const {
        if (!nodo) return 0;
        if (!nodo->left && !nodo->right) return 1;
        return num_hojas(nodo->left) + num_hojas(nodo->right);
    }

    int altura(const NodePointer &nodo) const {
        if (!nodo) return 0;
        return 1 + max(altura(nodo->left), altura(nodo->right));
    }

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
//nodos, hojas, altura
tuple <int, int, int> nodos_hojas_altura(BinTree<char> t){
  if(t.empty()){return {0,0,0};} //arbol vacio
  else if(t.left().empty() && t.right().empty()){return {1,1,1};}//arbol raiz - mirar si la raiz sola es hoja
  else{
    
    //IMPORTANTE EL AUTO!!!
    auto [nodos_izq, hojas_izq, altura_izq] = nodos_hojas_altura(t.left());
    auto [nodos_der, hojas_der, altura_der] = nodos_hojas_altura(t.right());
    int nodos = 1 + nodos_izq + nodos_der;
    int hojas = hojas_izq + hojas_der;
    int altura = 1 + max(altura_izq, altura_der);
    return {nodos, hojas, altura};
  }
}

// Implementa las funciones recursivas que sean necesarias.
/*int altura(BinTree<char> t){
    if(t.empty()){ return 0;  }
    else if(t.left().empty() && t.right().empty()){ return 1; }
    else{
        int altura_izq = altura(t.left());
        int altura_der = altura(t.right());
        return 1 + max(altura_izq, altura_der);
    }
}

int cont_hojas(BinTree<char> t){
    if(t.empty()){ return 0;  }
    else if(t.left().empty() && t.right().empty()){ return 1; }
    else{
        int hojas_izq = cont_hojas(t.left());
        int hojas_der = cont_hojas(t.right());
        return hojas_izq + hojas_der;
    }
}

int cont_nodos(BinTree<char> t){
    int nodos, hojas, altura;
    if(t.empty()){ return 0;  }
    else if(t.left().empty() && t.right().empty()){ return 1; }
    else{
        int nodos_izq = cont_nodos(t.left());
        int nodos_der = cont_nodos(t.right());
        return 1 + nodos_izq + nodos_der;
    }
}*/

//en tuple no se puede hacer .first, etc
void tratar_caso() {
  // Introduce aquí el código para tratar un caso de prueba.
  BinTree<char> t = read_tree<char>(cin);
  auto [nodos, hojas, altura] = nodos_hojas_altura(t);
  cout << nodos << " " << hojas << " " << altura;
  cout << "\n";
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

