// NOMBRE Y APELLIDOS:
// USUARIO DEL JUEZ:


#include "arbin.h"
#include <iostream>
#include <string>

using namespace std;



/*
Determinar justificadamente la complejidad del algoritmo:

*/
int suma(const Arbin<int>& a){
	if (a.esVacio()) return 0;
	return a.raiz() + suma(a.hijoIz()) + suma(a.hijoDer());
}
int contIzq(const Arbin<int>& a){
	if (a.esVacio()) return 0;
    return 1 + contIzq(a.hijoIz()) + contIzq(a.hijoDer());	
}

int num_correctivos(const Arbin<int>& a) {
	if (a.esVacio()) return 0;

    int correctivos = 0;
	if (!a.hijoDer().esVacio() )
	{
		int suma_der = suma(a.hijoDer());
        int nodos_izq = contIzq(a.hijoIz());
		if(a.raiz() ==  (suma_der - nodos_izq))
		correctivos = 1; 
	}
	return correctivos + num_correctivos(a.hijoDer()) + num_correctivos(a.hijoIz());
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
