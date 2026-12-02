/*
NOMBRE Y APELLIDOS:

USUARIO JUEZ ASIGNADO PARA EL EXAMEN:

*/

#include "Arbin.h"
#include "lista.h"
#include <iostream>
#include <string>
using namespace std;

// NO MODIFICAR
// clase para representar el valor de los nodos del árbol
class Consumidor {
private:
	string _cups;
	int _demanda;
public:
	string dameCups() const { return _cups; }
	int dameDemanda() const { return _demanda; }
	void ponCups(string cups) { _cups = cups; }
	void ponDemanda(int demanda) { _demanda = demanda; }
};

// NO MODIFICAR
// sobrecarga del operador << para objetos Consumidor
ostream& operator<<(ostream& os, const Consumidor& c) {
	os << c.dameCups() << " " << c.dameDemanda();
	return os;
}

// NO MODIFICAR
// sobrecarga del operador >> para objetos Consumidor
istream& operator>>(istream& is, Consumidor& c) {
	string cups;
	int demanda;
	is >> cups;
	c.ponCups(cups);
	is >> demanda;
	c.ponDemanda(demanda);
	return is;
}



/* DETERMINACION JUSTIFICADA DE LA COMPLEJIDAD:



*/

Lista<string> apagones(const Arbin<Consumidor>& a, int suministro) {
	// A IMPLEMENTAR
	

}


// NO MODIFICAR
// subprograma para mostrar una lista por pantalla
template <class T>
void pinta(const Lista<T>& lista) {
	typename Lista<T>::ConstIterator it = lista.cbegin();
	while (it != lista.cend()) {
		cout << it.elem() << " ";
		it.next();
	}
	cout << endl;
}

// NO MODIFICAR
// subprograma para leer un árbol
Arbin<Consumidor> lee_arbol(istream& in) {
	char c;
	in >> c;
	switch (c) {
	case '#': return Arbin<Consumidor>();
	case '[': {
		Consumidor e;
		in >> e;
  		in >> c;
		return Arbin<Consumidor>(e);
	}
	case '(': {
		Arbin<Consumidor> iz = lee_arbol(in);
		Consumidor e;
		in >> e;
		Arbin<Consumidor> dr = lee_arbol(in);
		in >> c;
		return Arbin<Consumidor>(iz, e, dr);
	}
	default: return Arbin<Consumidor>();
	}
}

// NO MODIFICAR
// función main()
int main() {
	 while (cin.peek() != EOF) {
			Arbin<Consumidor> a = lee_arbol(cin);
			int suministro;
			cin >> suministro;
			Lista<string> sinLuz;
			sinLuz = apagones(a, suministro);
			pinta(sinLuz);
		}
    return 0;       
}

