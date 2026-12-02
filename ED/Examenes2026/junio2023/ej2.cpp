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
  Apellidos y nombre: _________________________________
*/
//@ </answer>

#include <cassert>
#include <utility>
#include <iostream>
#include <fstream>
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

// ------------------------------------------------------------------
// Implementa el método pedido a continuación
// ------------------------------------------------------------------
//@ <answer>


// La función debe devolver:
//
//  - Primera componente: botín máximo alcanzable desde la raíz hasta alguna de
//    las hojas
//  - Segunda componente: vida mínima que se necesita para alcanzar el botín
//    indicado en la primera componente
//

pair<int, int> aux(const BinTree<int> &t){
    int vida, botin;
    if(t.empty()) return {0, 1};
    
    auto [botin_izq, vida_izq] = aux(t.left());
    auto [botin_der, vida_der] = aux(t.right());

    if(botin_izq > botin_der){
        botin +=  botin_izq;
        vida += vida_izq;
    }else if(botin_izq < botin_der){
        botin +=  botin_der;
        vida += vida_der;
    }else{
        if(vida_der < vida_izq){
            botin +=  botin_der;
            vida += vida_der;
        }else{
            botin +=  botin_izq;
            vida += vida_izq;   
        }
    }
    
    if(t.root() > 0){
        botin += t.root();
    }else if(t.root() <= 0){
        vida += abs(t.root());
        if(t.root() == 0) {
            vida--;
            if(vida < 1) vida = 1;
        }
    }
    return {botin, vida};
}

pair<int, int> botin_y_vida(const BinTree<int> &t) {
  // Implementa la función pedida.
  // ¡No te olvides del coste!
    if(t.empty())  return {0, 0};
    return aux(t);
}

//@ </answer>
// ------------------------------------------------------------------
// No modificar a partir de esta línea
// ------------------------------------------------------------------


void tratar_caso() {
  BinTree<int> t = read_tree<int>(cin);
  auto [botin, vida] = botin_y_vida(t);
  cout << botin << ' ' << vida << '\n';
}


int main() {
#ifndef DOMJUDGE
  std::ifstream in("sample2.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif
 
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