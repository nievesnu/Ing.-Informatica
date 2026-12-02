/** ADT Arbin: árboles binarios.
 @file Arbin.h */

 #ifndef __ARBIN_H
 #define __ARBIN_H
 
 #include <cstddef>
 #include "lista.h"
 #include "cola.h"

 using namespace std;
 
 /**
 Implementación del TAD Arbol binario mediante nodos y punteros en
 memoria dinámica
 
 Las operaciones son:
 
 - ArbolVacio: -> Arbin. Generadora que crea un árbol vacío.
 Implementada mediante un constructor sin parámetros.
 - ArbolSimple: Elem -> Arbin. Generadora que crea un árbol con
 un único nodo. Implementada mediante un constructor con parámetro
 el valor a poner en el nodo.
 - Cons: Arbin, Elem, Arbin -> Arbin. Generadora que construye un 
 árbol con un hijo izquierdo, un nodo raiz, y un hijo derecho.
 Implementada mediante un constructor que toma como primer argumento
 el hijo izquierdo, como segundo el valor a poner en la raiz, y como
 tercer argumento el hijo derecho. 
 - raiz: Arbin -> Elem. Observadora (parcial) que devuelve el valor
 de la raiz (no definida para árboles vacíos)
 - hijoIz: Arbin -> Arbin. Observadora (parcial) que devuelve el
 hijo izquierdo (no definida para árboles vacíos)
 - hijoDer: Arbin -> Arbin. Observadora (parcial) que devuelve el
 hijo derecho (no definida para árboles vacíos)
 - esVacio: Arbin -> bool. Observadora que determina si un árbol 
 es vacío o no
 
 @author Adaptada por Mercedes Gómez y José Luis Sierra a partir de una implementación de  Marco Antonio Gómez Martín, 2012
 */
 
 /// Excepción generada por algunos métodos
 class EArbolVacio{};
 
 template <class T>
 class Arbin {
    public:	  
        /** Constructor; operación ArbolVacío */
       Arbin() {
         _ra = NULL;
       };
       
        /** Constructor; operación ArbolSimple (construye un árbol con 
            un único nodo)
        
               @param elem Elemento a alojar en la raíz del árbol generado */
       Arbin(const T &elem) {
         _ra = new Nodo(elem);
         _ra->addRef();
       };
 
        /** Constructor; operación Cons (construye un árbol con un hijo izquierdo,
            una raíz y un hijo derecho)
            
               @param iz El hijo izquierdo 
            @param elem El valor a poner en la raíz	
             @param dr El hijo derecho
         */	  
       Arbin(const Arbin &iz, const T &elem, const Arbin &dr) {
         _ra = new Nodo(iz._ra,elem,dr._ra);
         _ra->addRef();
       };
       
       /** Devuelve el valor alojado en la raíz del árbol    
       
           error: Falla si el árbol está vacío (excepción EArbolVacio)
 
           @return El valor en la raíz 
        */	  
       const T& raiz() const { 
         if(_ra == NULL) {
            throw EArbolVacio();   
         }
         return _ra->_elem;       
       }
       
       /** Devuelve el hijo izquierdo del árbol    
       
           error: Falla si el árbol está vacío (excepción EArbolVacio)
 
           @return El hijo izquierdo
        */	  
       Arbin hijoIz() const {  
         if(_ra == NULL) {
           throw EArbolVacio();   
         }
         return Arbin(_ra->_iz);
         }  
       
 
       /** Devuelve el hijo derecho del árbol    
       
           error: Falla si el árbol está vacío (excepción EArbolVacio)
 
           @return El hijo derecho
        */	  
       Arbin hijoDer() const {  
         if(_ra == NULL) {
           throw EArbolVacio();  
         }
         return Arbin(_ra->_dr);
         }  
 
       /** Determina si el árbol está vacío.
       
           @return true si el árbol está vacío; false en otro caso
        */	  	  
       bool esVacio() const {
         return _ra == NULL; 	
       }
 
       
       /** Operador de igualdad entre árboles binarios
 
           @param el árbol cuya igualdad con el receptor quiere comprobarse
           
           @return true si los árboles son iguales; false en otro caso
        */	  	  	  	 	  	  
       bool operator==(const Arbin& a) const {  
         return sonIguales(_ra, a._ra); 
       }
 
       /** Operador de asignación
 
           @param el árbol que quiere asignarse al receptor
           
           @return una referencia al objeto receptor
        */	  	  	  	 	  	  	  
       Arbin& operator=(const Arbin& a) {
           if (this != &a) {   
               libera(_ra);
               if (a._ra != NULL) a._ra->addRef();
               _ra = a._ra;
           }
           return *this;
       }
 
       /** Constructor de copia
 
           @param el árbol que quiere copiarse
        */	  	  	  	 	  	  	  	  
       Arbin(const Arbin& a) {
        if(a._ra != NULL) a._ra->addRef();
        _ra = a._ra;
       }
 
       /** Destructor
        */	  	  	  	 	  	  	  	  	  
       ~Arbin() {
         libera(_ra);	
       }

       size_t numNodos() const {
         return numNodos(_ra);
        }

        bool esHoja() const {
            if (esVacio()) return false;
            return (_ra->_iz == nullptr && _ra->_dr == nullptr);
        }
        size_t numHojas() const {
            return numHojas(_ra);
        }
        size_t talla() const {
            return talla(_ra);
        }
        std::vector<T> frontera() const {
            std::vector<T> hojas;
            frontera(_ra, hojas);
            return hojas;
        }
        Arbin<T> espejo() const {
            return Arbin<T>(espejo(_ra));
        }
        T minElem() const {
            if (esVacio()) throw EArbolVacio();
            return minElem(_ra);
        }
        Lista<T> preorden() {
            Lista<T> resul;
            preordenAux(_ra, resul);
            return resul;
        }
        
        Lista<T> postorden() {
            Lista<T> resul;
            postordenAux(_ra, resul);
            return resul;
        }
        Lista<T> inorden() {
            Lista<T> resul;
            inordenAux(_ra, resul);
            return resul;
        }
        Lista<T> niveles() {
            Lista<T> resul;
            Cola<Nodo*> pendientes;
            if (_ra != NULL)
            {
                pendientes.pon(_ra);
                while (! pendientes.esVacia())
                {
                    Nodo* actual = pendientes.primero();
                    resul.pon_final(actual->_elem);
                    if (actual->_iz !=NULL)
                    {
                        pendientes.pon(actual->_iz);
                    }
                    if (actual->_dr !=NULL)
                    {
                        pendientes.pon(actual->_dr);
                    }
                    
                }
                
            }
            return resul;
        }

       
    private:
        /** 
         Clase Nodo que almacena internamente un nodo de un árbol. Para ello
         almacena: (i) el valor del nodo, (ii) un puntero al nodo raíz del árbol
         izquierdo, y (iii) un puntero al nodo raíz del árbol derecho.
         También se lleva la cuenta del número de punteros que apuntan a dicho
         nodo, para permitir la representación eficiente de árboles, permitiendo
         la compartición de estructura entre los mismos. 
         */
       class Nodo {
         public:
             /** Constructor por defecto
             */
            Nodo() : _iz(NULL), _dr(NULL), _nrefs(0) {}  
             /** Constructor; construye un nodo para un árbol unitario (sin
                 hijo izquierdo, sin hijo derecho)
                 
                 @param el valor a alojar en el nodo
              */ 				
            Nodo(const T &elem) : _elem(elem),_iz(NULL),_dr(NULL), _nrefs(0) {}
             /** Constructor; construye un nodo para un árbol con
                 hijo izquierdo e hijo derecho
                 
                 @param iz,  el hijo izquierdo
                 @param elem, el valor a alojar en la raíz				
                 @param dr, el hijo derecho
              */ 				
            Nodo(Nodo *iz, const T &elem, Nodo *dr) :
              _elem(elem), _iz(iz), _dr(dr), _nrefs(0) {
              if (iz != NULL) iz->addRef();
              if (dr != NULL) dr->addRef();
            }
             /** Contabiliza una nueva referencia al nodo
              */ 				
            void addRef() {_nrefs++;};
             /** Decrementa el contador de referencias al nodo
              */ 				
            void rmRef()  {_nrefs--;}
            T _elem;         // valor del nodo
            Nodo* _iz;       // hijo izquierdo
            Nodo* _dr;       // hijo derecho
            int _nrefs;      // número de referencias al nodo
       };
            /** Constructor privado; crea un nuevo árbol con una raíz dada
       
          @param ra, el nodo raíz del árbol
       */		 
       Arbin(Nodo* ra) {
           _ra = ra;
           if (_ra != NULL) _ra->addRef();
       }
 
       /** Liberación de la estructura de nodos, teniendo
           en cuenta la compartición.
       
          @param n, puntero a la raíz de la estructura a liberar
       */		 
      static void libera(Nodo *n) {
         if (n != NULL) {
           n->rmRef();
           if (n->_nrefs == 0) {
             libera(n->_iz);
             libera(n->_dr);
             delete n; 	  
           }
        }  
      }
       /** Comprobación de la igualdad entre dos estructuras de nodos.
       
          @param no, primera estructura
          @param n1, segunda estructura
          @return true si los punteros apuntan a estructuras que representan 
                  el mismo árbol, false en otro caso
       */		 
      
    static bool sonIguales(const Nodo *no, const Nodo* n1) {
        return no == n1 ||
            no != NULL && n1 != NULL &&
            no->_elem == n1->_elem &&
            sonIguales(no->_iz, n1->_iz) &&
            sonIguales(no->_dr, n1->_dr);
         
    }

    static size_t numNodos(const Nodo* n) {
        if (n == nullptr) return 0;
        return 1 + numNodos(n->_iz) + numNodos(n->_dr);
    }
    
    static size_t numHojas(const Nodo* n) {
        if (n == nullptr) return 0;
        if (n->_iz == nullptr && n->_dr == nullptr) return 1;
        return numHojas(n->_iz) + numHojas(n->_dr);
    }
    
    static size_t talla(const Nodo* n) {
        if (n == nullptr) return 0;
        return 1 + std::max(talla(n->_iz), talla(n->_dr));
    }
    
    static void frontera(const Nodo* n, std::vector<T>& hojas) {
        if (n == nullptr) return;
        if (n->_iz == nullptr && n->_dr == nullptr) {
            hojas.push_back(n->_elem);
        } else {
            frontera(n->_iz, hojas);
            frontera(n->_dr, hojas);
        }
    }
    
    static Nodo* espejo(const Nodo* n) {
        if (n == nullptr) return nullptr;
        Nodo* nuevo = new Nodo(n->_elem);
        nuevo->_iz = espejo(n->_dr);
        nuevo->_dr = espejo(n->_iz);
        if (nuevo->_iz) nuevo->_iz->addRef();
        if (nuevo->_dr) nuevo->_dr->addRef();
        return nuevo;
    }
    
    static T minElem(const Nodo* n) {
        T minimo = n->_elem;
        if (n->_iz != nullptr)
            minimo = std::min(minimo, minElem(n->_iz));
        if (n->_dr != nullptr)
            minimo = std::min(minimo, minElem(n->_dr));
        return minimo;
    }

    static void preordenAux(Nodo* n, Lista<T>& resul) {
        
        if (n != NULL){
            resul.pon_final(n->_elem);
            preordenAux(n->_iz, resul);
            preordenAux(n->_dr, resul);
        } 
    }

    static void postordenAux(Nodo* n, Lista<T>& resul) {
        
        if (n != NULL){
            postordenAux(n->_iz, resul);
            postordenAux(n->_dr, resul);
            resul.pon_final(n->_elem);
        } 
    }

    static void inordenAux(Nodo* n, Lista<T>& resul) {
        
        if (n != NULL){
            inordenAux(n->_iz, resul);
            resul.pon_final(n->_elem);
            inordenAux(n->_dr, resul);
        } 
    }
    
 
    Nodo* _ra; // puntero al nodo raíz
            
};

 #endif
 