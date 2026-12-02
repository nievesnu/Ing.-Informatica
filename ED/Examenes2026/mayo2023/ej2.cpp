/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ---------------------------------------------------
 *              Facultad de Informática
 *         Universidad Complutense de Madrid
 * ---------------------------------------------------
 */
 
 /*
 * MUY IMPORTANTE: Para realizar este ejercicio solo podéis
 * modificar el código contenido entre las etiquetas <answer>
 * y </answer>. Toda modificación fuera de esas etiquetas está
 * prohibida, pues no se tendrá en cuenta para la corrección.
 *
 * Tampoco esta permitido modificar las líneas que contienen
 * las etiquetas <answer> y </answer>, obviamente :-)
 */

//@ <answer>
/*
  Apellidos y nombre: 
*/
//@ </answer>


#include <iostream>
#include <fstream>
#include <cassert>
#include <memory>
#include <utility>
#include <tuple>

using namespace std;

// Implementación de árboles binarios.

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

// ---------------------------------------------------------------------------
// Escribe tu solución a continuación.
//
// Puedes definir funciones auxiliares. En ese caso, asegúrate de que están
// entre las etiquetas <answer> y </answer>, e indica el coste de cada una
// de ellas.
//@ <answer>
// ---------------------------------------------------------------------------

const int INF = 1000000000;         // +Infinito
const int MINUS_INF = -1000000000;  // -Infinito
bool aux(const BinTree<int> &t, int min_pares, int max_pares, int min_impares, int max_impares){
    if(t.empty()) return true;
    if(t.right().empty() && t.left().empty()) return true;
    if(t.root() % 2 == 0){//si es par
        if (t.root() < min_pares || t.root() > max_pares) return false;
        
         return aux(t.left(), t.root() + 1, max_pares, min_impares, max_impares)
          && aux(t.right(), min_pares, t.root() - 1, min_impares, max_impares);
        
    }else{//si es impar
        if (t.root() < min_impares || t.root() > max_impares) return false;
        
        return aux(t.left(), min_pares, max_pares, min_impares, t.root() - 1)
          && aux(t.right(), min_pares, max_pares, t.root() + 1, max_impares);
        
    }
}
bool es_abbp(const BinTree<int> &t) {
  // Implementar.
  // ¡No te olvides del coste!
   return aux(t, MINUS_INF, INF, MINUS_INF, INF);
}

// ---------------------------------------------------------------------------
// No modifiques nada por debajo de esta línea
// ---------------------------------------------------------------------------
//@ </answer>

// Función que trata un caso de prueba
void tratar_caso() {
  // Leemos un árbol de la entrada
  BinTree<int> t = read_tree<int>(cin);
  // Imprimimos el resultado tras llamar a es_abbp
  cout << (es_abbp(t) ? "SI" : "NO") << endl;
}


int main() {
#ifndef DOMJUDGE
  std::ifstream in("sample2.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

  // Leemos el número de casos de prueba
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