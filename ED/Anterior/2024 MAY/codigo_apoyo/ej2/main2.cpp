/*
NOMBRE Y APELLIDOS:

USUARIO JUEZ ASIGNADO PARA EL EXAMEN:

*/

#include "Arbin.h"
#include <iostream>
#include <string>
using namespace std;

/* DETERMINACION JUSTIFICADA DE LA COMPLEJIDAD:
	
	
	
*/
char max_vocalizado(const Arbin<char>& a) {
	// A IMPLEMENTAR
}


/* A PARTIR DE AQUI NO MODIFICAR */

Arbin<char> lee_arbol(istream& in) {
	char c;
	in >> c;
	switch (c) {
	case '#': return Arbin<char>();
	case '[': {
		char raiz;
		in >> raiz;
  		in >> c;
		return Arbin<char>(raiz);
	}
	case '(': {
		Arbin<char> iz = lee_arbol(in);
		char raiz;
		in >> raiz;
		Arbin<char> dr = lee_arbol(in);
		in >> c;
		return Arbin<char>(iz, raiz, dr);
	}
	default: return Arbin<char>();
	}
}

int main() {
	Arbin<int> arbol;
	while (cin.peek() != EOF)  {
		Arbin<char> a = lee_arbol(cin);
		cout << max_vocalizado(a) << endl;
		string resto_linea;
		getline(cin, resto_linea);
	}
    return 0;       
}