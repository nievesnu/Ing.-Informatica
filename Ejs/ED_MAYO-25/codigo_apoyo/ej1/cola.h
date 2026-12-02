/*
NOMBRE Y APELLIDOS:

USUARIO JUEZ ASIGNADO PARA EL EXAMEN:

*/

// TAD Cola que incluye la operación   int numElems() const 
// Dicha operación devuelve el número de elementos de la cola.

#include <iostream>

using namespace std;

class EColaVacia {};

template <class T>
class Cola {
public:

	/* DETERMINACIÓN JUSTIFICADA DE LA COMPLEJIDAD:



   */
	Cola<T> prefijo(unsigned int k) {
		// A IMPLEMENTAR

	}
		

	/* DETERMINACIÓN JUSTIFICADA DE LA COMPLEJIDAD:



   */
	Cola<T> sufijo(unsigned int k) {
		// A IMPLEMENTAR

	}
		


	void imprime() {
		Nodo* act = _prim;
		while (act != nullptr) {
			cout << act->_elem << " ";
			act = act->_sig;
		}
	}


	Cola() : _prim(NULL), _ult(NULL), _numElems(0) { }  

	int numElems() const {
		return _numElems;
	}


	void pon(const T &elem) {
		Nodo *nuevo = new Nodo(elem);
		if (esVacia()) _prim = nuevo; 
		else _ult->_sig = nuevo;
		_ult = nuevo;
		_numElems++; 
	}

	void quita() {
		if (esVacia()) throw EColaVacia();
		Nodo *aBorrar = _prim;
		if (_prim == _ult) _prim = _ult = NULL;
		else _prim = _prim->_sig;
		delete aBorrar;
		_numElems--; 

	}

	const T &primero() const {
		if (esVacia()) throw EColaVacia();
		return _prim->_elem;
	}

	bool esVacia() const {
		return _prim == NULL;
	}

	~Cola() {
		libera();
		_prim = _ult = NULL;
	}

	Cola(const Cola<T> &other){
		copia(other);
	}

	Cola<T> &operator=(const Cola<T> &other) {
		if (this != &other) { 
			libera();
			copia(other);
		}
		return *this;
	}

	bool operator==(const Cola<T>& rhs) const {
		if (_numElems != rhs._numElems) 
			return false;
		else { 
			Nodo* p1 = _prim;
			Nodo* p2 = rhs._prim;
			while ((p1 != NULL) && (p2 != NULL) && (p1->_elem == p2->_elem)) {
				p1 = p1->_sig;
				p2 = p2->_sig;
			}
			return (p1 == NULL) && (p2 == NULL);
		}
	}

private:
	class Nodo {
	public:
		Nodo() : _sig(NULL) {}
		Nodo(const T &elem) : _elem(elem), _sig(NULL) {}
		Nodo(const T &elem, Nodo *sig) :  _elem(elem), _sig(sig) {}

		T _elem;
		Nodo *_sig;
	};

	void copia(const Cola &other) {
		if (other.esVacia()) {
			_prim = _ult = NULL;
			_numElems = 0; 
		}
		else {
			Nodo *puntAOrigen = other._prim; 
			Nodo *ultimo; 
			_prim = new Nodo(puntAOrigen->_elem); 
			ultimo = _prim; 
			while (puntAOrigen->_sig != NULL) { 
				puntAOrigen = puntAOrigen->_sig; 
				ultimo->_sig = new Nodo(puntAOrigen->_elem); 
				ultimo = ultimo->_sig; 
			}
			_ult = ultimo;
			_numElems = other._numElems; 
		}
	}

	void libera() {
		while (_prim != NULL) {
			Nodo *aBorrar = _prim;
			_prim = _prim->_sig;
			delete aBorrar;
		}
	}

	
	/** Puntero al primer elemento. */
	Nodo *_prim;

	/** Puntero al último elemento. */
	Nodo *_ult;

	/** Número de elementos */
	int _numElems;

};

