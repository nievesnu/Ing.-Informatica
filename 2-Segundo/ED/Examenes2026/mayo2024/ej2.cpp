/* ----------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ----------------------------------------------------
 *   Examen final. Convocatoria ordinaria (mayo 2024)
 *                   Ejercicio 2      
 * ----------------------------------------------------
 */

/*
 * MUY IMPORTANTE: Para realizar este ejercicio solo puedes modificar el
 * código contenido entre las etiquetas <answer> y </answer>. Toda
 * modificación fuera de esas etiquetas no está permitida, salvo para añadir
 * directivas #include.
 *
 * Tampoco esta permitido modificar las líneas que contienen las etiquetas
 * <answer> y </answer>, obviamente :-)
 */

//@ <answer>
/*
 * Nombre y apellidos: ____________________________________________
 */
//@ </answer>


#include <iostream>
#include <fstream>
#include <utility>
#include <cassert>
#include <iostream>
#include <iterator>
#include <memory>


// Implementación de árboles binarios vista en clase.
// No se permite modificar esta clase.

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

// ------------------------------------------------------------------
// Modificar a partir de aquí
// ------------------------------------------------------------------
//@ <answer>

// Añade las funciones auxiliares que necesites, e indica su coste.
//coste O(N) n numero de nodos de la montana 
int aux_max (const BinTree<int> &a, int &max_total){
    if(a.empty()) return 0;
    int m_izq = aux_max(a.left(), max_total);
    int m_der = aux_max(a.right(), max_total);
    int ruta = m_izq + a.root() + m_der;
    if(ruta > max_total) max_total = ruta;
    return a.root() + max(m_izq, m_der);
}

// Implementa la función pedida a continuación, e indica su coste.
//coste o(N) pq llama al aux_max q tiene ese coste y hace el recorrido 
//el resto de operaciones son O(1)
int max_interes_ruta(const BinTree<int> &montanya) {
  // Implementar
  int maximo = 0;
  aux_max(montanya, maximo);
  return maximo;
}

//@ </answer>
// ------------------------------------------------------------------
// No modificar a partir de aquí
// ------------------------------------------------------------------


// Función para tratar un caso de prueba

bool tratar_caso() {
  BinTree<int> arbol = read_tree<int>(cin);
  if (arbol.empty()) return false;
  cout << max_interes_ruta(arbol) << "\n";
  return true;
}

int main() {
  // Si estás ejecutando el programa en tu ordenador, las siguientes líneas
  // redirigiran cualquier lectura de cin al fichero 'sample.in'. Esto es
  // útil para no tener que teclear los casos de prueba por teclado cada vez
  // que ejecutas el programa.
  //
  // Si prefieres teclear los casos de prueba por teclado en tu ordenador,
  // comenta las líneas comprendidas entre los #ifndef y #endif
#ifndef DOMJUDGE
  std::ifstream in("sample2.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

  // Llamamos a `tratar_caso` hasta que se agoten los casos de prueba
  while (tratar_caso()) { }

  // Comenta esto también si has comentado lo anterior.
#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif
  return 0;
}
