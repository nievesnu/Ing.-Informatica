/*
NOMBRE Y APELLIDOS:

USUARIO DomJudge ASIGNADO:

*/

#include "yoMeVacuno.h"


/*
o(1) asignacion de variables constante
*/
YoMeVacuno::YoMeVacuno(tAnio anio, tNumVacunas n) {
	ano = anio;
	numVacunas = n;
}

/*
o(1) asignacion de variables constante
*/
void YoMeVacuno::fija_Anio_NumVacunas(tAnio anio, tNumVacunas n) {
	ano = anio;
	numVacunas += n;
}

/*
asignacion no constante O(logn)por diccionario como arbol binario 
*/
void YoMeVacuno::registra_centro(tIdCentro id, tDireccion dir) {
	if (centros.contiene(id))
	{
		throw  ECentroDuplicado();
	}
	Lista<tIdCiudadano> listaEspera;
	centros.inserta(id, dir);
	vacunar.inserta(id,listaEspera);
}

/*
asignacion no constante O(logn)por diccionario como arbol binario 
*/
void YoMeVacuno::registra_ciudadano(tIdCiudadano id, tAnio anio) {
	if (regCiu.contiene(id))
	{
		throw ECiudadanoDuplicado();
	}
	regCiu.inserta(id, anio);
}

/*
 
*/
void YoMeVacuno::pide_cita(tIdCiudadano id) {
	if (!regCiu.contiene(id))
	{
		throw ECiudadanoInexistente();
	}else if(regCiu.valorPara(id) != ano){
		throw EAnioErroneo();
	}

	//para iterar complejidad o(n)
	for (auto i = citas.cbegin(); i != citas.cend(); i.next())
	{
		if (id == i.elem())
		{
			throw EExisteCita();
		}
		
	}

	/* regCiu<tIdCiudadano, pair <bool, tAnio>> en private yo me vacuno
		try{
		pair <bool, tAnio> ciudadano;
			ciudadano = regCiu.valorPara(id);
			ciudadano.second!= ano;
			throw EAnioErroneo();
			if(ciudadano.primero()){
			throw EExisteCita
			};
		}
		catch(EClaveErronea)
		{
			ECiudadanoInexistente();
		}
		citas.pon_final(id);
		Esto tiene costo o(logn) q es el valor de valorPara
		si usasemos diccionario hash seria o(1)
	*/
	citas.pon_final(id);
}

/*
costo o(1) consulta variable de una lista
*/
bool YoMeVacuno::en_espera() {
	return !citas.esVacia();	
}

/*
O(nlogn) = n veces repetir valorpara que tiene coste O(logn) en un dicc, en hash es O(n)
Diccionario normal es ordenado :)
*/
Lista<Asignacion> YoMeVacuno::atiende_solicitudes() {
	Lista<Asignacion> resul;
	Asignacion asig;
	if (citas.esVacia() || numVacunas == 0) return resul;
	if (centros.esVacio()) throw EErrorDeAtencion();

	//auto es => Diccionario<tIdCentro, tDireccion>:: ConstIterator	
	//Diccionario<tIdCentro, tDireccion>:: ConstIterator itCentros = centros.cbegin(); == auto itCentros = centros.cbegin();
	
	auto itCentros = centros.cbegin(); //la c de cbegin es q es iterador constante y no se pueded eliminar ni modificar
	
	for (auto i = citas.begin(); i != citas.end() && numVacunas > 0; i.next())
	{
		asig.ponCentro(itCentros.clave());
		asig.ponDireccion(itCentros.valor());
		asig.ponCiudadano(i.elem());
		Lista<tIdCiudadano> listaEspera= vacunar.valorPara(itCentros.clave());
		listaEspera.pon_final(i.elem());
		vacunar.inserta(itCentros.clave(),listaEspera);
		numVacunas--;
		i = citas.eliminar(i); //eliminar devuelve la pos siguiente al it eliminado y lo cogemos y asignamos a i
		resul.pon_final(asig);
		if (itCentros == centros.cend())
		{
			itCentros = centros.cbegin();
		}else itCentros.next();
	}
	
	return resul;
}

/*
 o(logn) valorpara y contiene que tienen coste O(logn), el resto son asignaciones cnts
*/
bool YoMeVacuno::administra_vacuna(tIdCentro idCentro) {
	bool administrada = true;
	if (!vacunar.contiene(idCentro)) throw ECentroInexistente();
	Lista<tIdCiudadano> listaEspera = vacunar.valorPara(idCentro);
	if (listaEspera.esVacia()) return !administrada;
	regCiu.borra(listaEspera.primero());
	listaEspera.quita_ppio();
	return administrada;
}
