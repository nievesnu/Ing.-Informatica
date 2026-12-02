/*Tenemos un árbol binario cuya raíz se acaba de infectar con un virus que se propaga cada minuto de un
nodo infectado a sus dos hijos. Tenemos que salvar todos los nodos que podamos. Y para ello podemos
cortar ramas del árbol. Si un subárbol queda desconectado de la parte del árbol con nodos infectados,
ya no se infectará. Sabiendo que nosotros tardamos también un minuto en cortar una rama, ¿cuál es el
número máximo de nodos que podemos salvar de la infección?*/
// Salvemos el árbol
// -----------------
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

template <typename T>
//tamaño y salvados
pair<int, int> max_aux(const BinTree<T> &arbol){
    if (arbol.empty()) return {0,0};
    auto[tam_izq, salvados_izq] = max_aux(arbol.left());
    auto[tam_der, salvados_der] = max_aux(arbol.right());
    
    int tam = 1 + tam_izq + tam_der;
    int salvados = max(tam_izq + salvados_der, tam_der + salvados_izq);
    
    return{tam, salvados};
    
}

template <typename T>
int max_nodos_salvables(const BinTree<T> &arbol) {
  // Implementa aquí la función pedida. No puedes
  // modificar la cabecera, pero puedes apoyarte en funciones
  // auxiliares, si necesitas devolver más de un resultado.
    return max_aux(arbol).second;
}


// Función que trata un caso de prueba
void tratar_caso() {
  BinTree<char> t = read_tree<char>(cin);
  cout << max_nodos_salvables(t) << "\n";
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

