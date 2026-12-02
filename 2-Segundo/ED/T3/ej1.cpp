#include "arbin.h"
#include <iostream>
#include <string>

using namespace std;


unsigned int positivos(const Arbin<int>& a, int &valor) {
    if (a.esVacio()) return 0;
    if (a.raiz() > 0){
        int c;
        c++;
        return positivos(a.hijoIz(), c);
    }
}

/** Indica aqu�, razonadamente, la complejidad de numero_neutros: recorre el arbol en postorden y por tanto 
tiene una complejidad O(n) siendo n el numero de nodos recorridos
*/

unsigned int aux(const Arbin<int>& a, unsigned int &neutros) {
    if (a.esVacio()) return 0;
    unsigned int pos_izq = aux(a.hijoIz(), neutros);
    unsigned int pos_der = aux(a.hijoDer(), neutros);
    
    if (pos_izq == pos_der) neutros++;
    
    unsigned int total_pos = pos_izq + pos_der + (a.raiz() > 0 ? 1 : 0);
    return total_pos;
}

unsigned int numero_neutros(const Arbin<int>& a) {
    unsigned int neutros = 0;
    aux(a, neutros);    
    return neutros;
}

Arbin<int> lee_arbol(istream& in) {
	char c;
	in >> c;
	switch (c) {
	case '#': return Arbin<int>();
	case '[': {
		int raiz;
		in >> raiz;
  		in >> c;
		return Arbin<int>(raiz);
	}
	case '(': {
		Arbin<int> iz = lee_arbol(in);
		int raiz;
		in >> raiz;
		Arbin<int> dr = lee_arbol(in);
		in >> c;
		return Arbin<int>(iz, raiz, dr);
	}
	default: return Arbin<int>();
	}
}


int main() {
	Arbin<int> arbol;
	while (cin.peek() != EOF)  {
		Arbin<int> a = lee_arbol(cin);
		cout << numero_neutros(a) << endl;
		string resto_linea;
		getline(cin, resto_linea);
	}
	return 0;
}
