// ¿Es un árbol binario completo o semicompleto?
// ---------------------------------------------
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

//primero la funcion de la altura del arbol q usan completo y semi
int altura(BinTree<char> t){
    if(t.empty()){ return 0;  }
    else if(t.left().empty() && t.right().empty()){ return 1; }
    else{
        int altura_izq = altura(t.left());
        int altura_der = altura(t.right());
        return 1 + max(altura_izq, altura_der);
    }
}

template <typename T>
pair <bool, int> es_completo_aux(const BinTree<T> &t){
    if (t.empty()) return {true, 0};
    else{
        auto [es_completo_iz, altura_iz] = es_completo_aux(t.left());
        auto [es_completo_der, altura_der] = es_completo_aux(t.right());
        return {es_completo_iz && es_completo_der && altura_iz == altura_der, 
                1 + max(altura_iz, altura_der)};
    }    
}

//O(n)
template <typename T>
bool es_completo(const BinTree<T> &t){
    return es_completo_aux(t).first; //cogemos solo la primera componente
}

template<typename T>
// Implementa las funciones recursivas que sean necesarias

//hacer un pair con <enum [N, C, S] de char, altura>

bool semicompleto(const BinTree<T> &t){

  

  if (t.empty()) return false; //si es vacio no es semi pq es completo
  int max_nivel = 0;
  int cur_nivel = 0;
  if (t.left().empty() && t.right().empty()) 
  cur_nivel++; 
  else(){
    if(max_nivel < cur_nivel) max_nivel = cur_nivel;
    
  }

  
}

void tratar_caso() {
  // Introduce aquí el código para tratar un caso de prueba.
  int casos; //casos de prueba
  cin >> casos;
  BinTree<char> t = read_tree<char>(cin);

  while (casos!=0)
  {
    if(es_completo(t)) cout << "COMPLETO"<< endl;
    else if(semicompleto(t)) cout << "SEMICOMPLETO"<< endl;
    else cout << "NADA"<< endl;
    casos++;
  }
  
  // ...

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

