#include "arbin.h"
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;


// Puedes añadir las funciones auxiliares que estimes necesarias

    /* DETERMINACION JUSTIFICADA DE LA COMPLEJIDAD:
	rep recorre todo el arbol asi que es o(N)
    se llama a rep en cada nodo dentro de la funcion auxiliar asi que hace O(N) *O(N)
    el costo toal es de o(n^2)	
	*/

int rep(const Arbin<int>& a, int cont){
    if (a.esVacio()) return 0;
    int repeticiones;
    if (a.raiz() == cont)
    {
       repeticiones = 1;
    }else{
        repeticiones = 0;
    }
    return repeticiones + rep(a.hijoDer(), cont) + rep(a.hijoIz(), cont);   
    
}

bool k_exclusivoAux(const Arbin<int>& a, int k) {
    if (a.esVacio()) return true;
    int repes = rep(a, a.raiz());
    if (repes > k) return false;
    
    return k_exclusivoAux(a.hijoIz(), k) && k_exclusivoAux(a.hijoDer(), k);   
}

bool k_exclusivo(const Arbin<int>& a, int k) {
    return k_exclusivoAux(a, k); 
}

// NO MODIFICAR NADA A PARTIR DE AQUI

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
		int k;
		cin >> k;
		if (k_exclusivo(a, k)) {
			cout << "SI" << endl;
		}
		else {
			cout << "NO" << endl;
		}
		string resto_linea;
		getline(cin, resto_linea);
	}
    return 0;       
}