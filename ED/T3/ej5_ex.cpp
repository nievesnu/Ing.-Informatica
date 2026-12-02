#include "arbin.h"
#include <iostream>
#include <string>

using namespace std;


/*
Determinar justificadamente la complejidad del algoritmo:

*/
//devuelve la suma de los valores del lado derecho
int sumaDer(const Arbin<int>& a){
    if (a.esVacio()) return 0;
    int suma = a.raiz() + sumaDer(a.hijoDer()) + sumaDer(a.hijoIz());
    return suma;
}
//devuelve el numero de nodos del lado izq
int numNodosIzq(const Arbin<int>& a){
    if (a.esVacio()) return 0;
    int cont = 1 + numNodosIzq(a.hijoDer())+ numNodosIzq(a.hijoIz());
    return cont;
}

bool esCorrectivo(const Arbin<int>& a){
    if (a.esVacio() || a.hijoDer().esVacio()) return false;
    int dif = sumaDer(a.hijoDer()) - numNodosIzq(a.hijoIz());
    return a.raiz() == dif;    
}

int num_correctivos(const Arbin<int>& a) {
	int cont =0;
    if (esCorrectivo(a))
    {
        cont += 1;
    }    
    cont = cont + num_correctivos(a.hijoDer());
    cont = cont + num_correctivos(a.hijoIz());
    return cont;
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
		cout << num_correctivos(a) << endl;
		string resto_linea;
		getline(cin, resto_linea);
	}
	return 0;
}
