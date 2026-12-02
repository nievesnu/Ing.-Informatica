/**
  NOMBRE Y APELLIDOS:
  LABORATORIO:
  PUESTO:
  USUARIO DE DOMJUDGE USADO EN EL EXAMEN:
*/

#include "GestionAdmisiones.h"

/** 
Implementación de las operaciones de la clase Paciente 
*/

Paciente::Paciente(const string& nombre, unsigned int edad, const string& sintomas):
    _nombre(nombre),  _sintomas(sintomas), _edad(edad) {}	

unsigned int Paciente::edad() const {
   return _edad;	
}
const string& Paciente::nombre() const {
   return _nombre;	
}
const string& Paciente::sintomas() const {
   return _sintomas;	
}

/**
Implementa aquí los métodos de las clases adicionales
*/

 
/**
Debes completar la implementación de las operaciones de GestionAdmisiones,
y justificar la complejidad de los mismos.
*/ 


/**
 COMPLEJIDAD: O(1) inicializado solo con el constructor
*/
GestionAdmisiones::GestionAdmisiones() {
	
}

/**
 COMPLEJIDAD: O(1) solo hay inserciones y accesos ningun tipo de recorrido
*/
void GestionAdmisiones::an_paciente(CodigoPaciente codigo, const string& nombre, unsigned int edad, const string& sintomas, Gravedad gravedad) {
    Paciente p{nombre, edad, sintomas};
    
    if(_pacientes.contiene(codigo)) throw EPacienteDuplicado();
    else _pacientes.inserta(codigo, pair(p, gravedad));
    if(gravedad == LEVE) _listaLeve.pon_ppio(codigo);
    if(gravedad == NORMAL) _listaNormal.pon_ppio(codigo);
    if(gravedad == GRAVE) _listaGrave.pon_ppio(codigo);
}

/**
 COMPLEJIDAD: solo hay accesos y como es un hash valorpara es O(1) y la funcion tambien
*/
void GestionAdmisiones::info_paciente(CodigoPaciente codigo, string& nombre, unsigned int& edad, string& sintomas) const {
    if(!_pacientes.contiene(codigo)) throw EPacienteNoExiste();
    auto par = _pacientes.valorPara(codigo);  // pair<Paciente, Gravedad>
    const Paciente& p = par.first;

    nombre = p.nombre();
    edad = p.edad();
    sintomas = p.sintomas();
}

/**
 COMPLEJIDAD: esVacia y primero son constantes por lo que O(1)
*/
void GestionAdmisiones::siguiente(CodigoPaciente& codigo, Gravedad& gravedad) const {
if (_listaGrave.esVacia() && _listaNormal.esVacia() && _listaLeve.esVacia()) throw ENoHayPacientes();
    if (!_listaGrave.esVacia()) {
        codigo = _listaGrave.primero();
        gravedad = GRAVE;
    }
    else if (!_listaNormal.esVacia()) {
        codigo = _listaNormal.primero();
        gravedad = NORMAL;
    }
    else {  // leve
        codigo = _listaLeve.primero();
        gravedad = LEVE;
    }
}

/**
 COMPLEJIDAD: O(1) solo hace comprobaciones de listas 
*/
bool GestionAdmisiones::hay_pacientes() const {  
    return !_listaGrave.esVacia() || !_listaNormal.esVacia() || !_listaLeve.esVacia();
}

/**
 COMPLEJIDAD: O(n) en el peor caso porque:
 contiene(codigo) busqueda en el dicc hash es 0(1)
 while(it) hace recorrido de una lista (solo 1 depende de gravedad), en el peor caso es O(n) en el mejor es O(it) dependiendo del numero de veces q itere el indice
 borra() del dicc es O(1) pq tiene costo amortizado
*/
void GestionAdmisiones::elimina(CodigoPaciente codigo) {
    if (!_pacientes.contiene(codigo)) return;
    auto pair = _pacientes.valorPara(codigo);

    Gravedad g = pair.second;
    if (g==GRAVE)
    {
        auto it =  _listaGrave.begin();
        while(it!= _listaGrave.end()){
            if(it.elem() == codigo){
               _listaGrave.eliminar(it);
               break;
            }
            it.next();
        }

    }else if (g == NORMAL)
    {
        auto it =  _listaNormal.begin();
        while(it!= _listaNormal.end()){
            if(it.elem() == codigo){
               _listaNormal.eliminar(it);
               break;
            }
            it.next();
        }
    }else{ //LEVE
        auto it =  _listaLeve.begin();
        while(it!= _listaLeve.end()){
            if(it.elem() == codigo){
               _listaLeve.eliminar(it);
               break;
            }
            it.next();
        }   
    }
    _pacientes.borra(codigo);    
}
   
