/*
NOMBRE Y APELLIDOS:

USUARIO JUEZ ASIGNADO PARA EL EXAMEN:

*/


// Puedes incluir los #include que creas necesarios
#include "arbin.h"
#include <iostream>
#include <string>
using namespace std;

int contador(const Arbin<int>& a, int k){
    if (a.esVacio()) return 0;
    int iz =  contador(a.hijoIz(), k);
    int der = contador(a.hijoDer(), k);
    int r = (a.raiz() == k ? 1 : 0);
    return iz + der + r;
}

// Puedes añadir las funciones auxiliares que estimes necesarias

/* DETERMINACION JUSTIFICADA DE LA COMPLEJIDAD:



*/
bool k_exclusivo(const Arbin<int>& a, int k) {
    // A IMPLEMENTAR
    if (a.esVacio()) return true;
    if(contador(a, a.raiz())>k) return false;
    return k_exclusivo(a.hijoIz(), k) && k_exclusivo(a.hijoDer(), k);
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