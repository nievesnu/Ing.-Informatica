#include "arbin.h"
#include <iostream>
#include <string>

using namespace std;


/** Indica aqu�, razonadamente, la complejidad de numero_neutros

*/

unsigned int numero_neutrosAux(const Arbin<int>& a, unsigned int &cont) {
   
    if(a.esVacio()){
        return 0;
    } else {
        // Llamadas recursivas a los hijos
        unsigned int izPositivos = numero_neutrosAux(a.hijoIz(), cont);
        unsigned int drPositivos = numero_neutrosAux(a.hijoDer(), cont);

        // Si el nodo actual es neutro (igual número de positivos en ambos lados)
        if (izPositivos == drPositivos) cont++;

        // Contamos si el nodo actual es positivo (>0)
        unsigned int actualPositivo = (a.raiz() > 0) ? 1 : 0;

        // Total de positivos en el subárbol actual
        return izPositivos + drPositivos + actualPositivo;
    }   
}


unsigned int numero_neutros(const Arbin<int>& a) {
    unsigned int contador = 0;
    numero_neutrosAux(a, contador);
    return contador;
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
