// NO MODIFIQUES NADA DE LO QUE APARECE EN ESTE FICHERO

#include <iostream>
#include <string>
using namespace std;
#include "mcdonovans.h"
#include "lista.h"


bool lee_lista(Lista<InfoRider>& lista) {
	bool noVacia;
	int n_elems;
	cin >> n_elems;
	if (n_elems >= 0) {
		while (n_elems-- != 0) {
			tMatricula m;
			tNombre n;
			InfoRider ir;
			cin >> m >> n;
			ir.ponMatricula(m);
			ir.ponNombre(n);
			lista.pon_final(ir);
		}
		noVacia = true;
	}
	else {
		noVacia = false;
	}
	return noVacia;
}


void iniciaJornada(Mcdonovans& m) {
	Lista<InfoRider> lista;
	lee_lista(lista);
	try {
		if (m.inicio_jornada(lista))
			cout << "RIDERS_INCORPORADOS" << endl;
		else
			cout << "SIN_RIDERS" << endl;
	}
	catch (EJornadaIniciada) {
		cout << "YA_HAY_RIDERS" << endl;
	}
}


void registraPedido(Mcdonovans& m) {
	tIdPedido id;
	tDireccion dir;
	cin >> id >> dir;
	try {
		m.registra_pedido(id, dir);
		cout << "REGISTRO_PEDIDO_OK" << endl;
	}
	catch (EPedidoDuplicado) {
		cout << "ID_PEDIDO_DUPLICADO" << endl;
	}
}


void estadoPedido(const Mcdonovans& m) {
	tIdPedido id;
	cin >> id;
	try {
		switch (m.estado_pedido(id)) {
		case en_preparacion: cout << "EN_PREPARACION" << endl; break;
		case preparado: cout << "PREPARADO" << endl; break;
		case en_camino: cout << "EN_CAMINO" << endl; break;
		}
	}
	catch (EPedidoInexistente) {
		cout << "ID_PEDIDO_INEXISTENTE" << endl;
	}
}


void pedidoPreparado(Mcdonovans& m) {
	tIdPedido id;
	cin >> id;
	try {
		if (m.pedido_preparado(id))
			cout << "OK" << endl;
		else
			cout << "ACCION_SIN_EFECTO" << endl;
	}
	catch (EPedidoInexistente) {
		cout << "ID_PEDIDO_INEXISTENTE" << endl;
	}
}


void enEspera(const Mcdonovans& m) {
	if (m.esperando_en_fila())
		cout << "HAY_PEDIDOS_EN_FILA_PREPARADOS" << endl;
	else
		cout << "NO_HAY_PEDIDOS_EN_FILA_PREPARADOS" << endl;
}


void pedidoEnCamino(Mcdonovans& m) {
	try {
		InfoRider ir;
		InfoPedido ip;
		m.pedido_enCamino(ir, ip);
		cout << ip.dameId() << " " << ip.dameDireccion() << " ASIGNADO A " << ir.dameMatricula() << " " << ir.dameNombre() << endl;
	}
	catch (EErrorAsignacion) {
		cout << "ERROR_ASIGNACION" << endl;
	}
}

void pedidoEntregado(Mcdonovans& m) {
	try {
		tIdPedido id;
		cin >> id;
		if (m.pedido_entregado(id))
			cout << "ADIOS_PEDIDO" << endl;
		else
			cout << "PEDIDO_ACTIVO" << endl;
	}
	catch (EPedidoInexistente) {
		cout << "ID_PEDIDO_INEXISTENTE" << endl;
	}
}



int main() {
	Mcdonovans repartidores;
	string comando;

	while (cin >> comando) {
		if (comando == "iniciaJornada") iniciaJornada(repartidores);
		else if (comando == "registraPedido") registraPedido(repartidores);
		else if (comando == "estadoPedido") estadoPedido(repartidores);
		else if (comando == "pedidoPreparado") pedidoPreparado(repartidores);
		else if (comando == "enEspera") enEspera(repartidores);
		else if (comando == "pedidoEnCamino") pedidoEnCamino(repartidores);
		else if (comando == "pedidoEntregado") pedidoEntregado(repartidores);
	}
	return 0;
}


