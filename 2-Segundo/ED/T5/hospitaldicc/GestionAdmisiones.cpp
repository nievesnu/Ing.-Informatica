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
    _nombre(nombre), _sintomas(sintomas), _edad(edad) {}	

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
y justificar la complejidad de las mismas.
*/ 

/**
 COMPLEJIDAD: O(1) operacion constructora de un dicc coste constante
*/
GestionAdmisiones::GestionAdmisiones() {
}

/**
 COMPLEJIDAD: O(n) que es el mayor coste de una operacion dentro de una funcion, es el cosot de inserta()
*/
void GestionAdmisiones::an_paciente(CodigoPaciente codigo, const string& nombre, unsigned int edad, const string& sintomas) {
    Paciente p(nombre, edad, sintomas);
    if(pacientes.contiene(codigo)) throw EPacienteDuplicado();
    
    pacientes.inserta(codigo, p);
    ordenLlegada.pon_final(codigo);
}

/**
 COMPLEJIDAD: O(logn) pq las funciones valorPara() y contiene() son de mayor coste el resto son asignaciones
*/
void GestionAdmisiones::info_paciente(CodigoPaciente codigo, string& nombre, unsigned int& edad, string& sintomas) const {
    if(!pacientes.contiene(codigo)) throw EPacienteNoExiste();
    const Paciente &p = pacientes.valorPara(codigo);
    nombre = p.nombre();
    edad = p.edad();
    sintomas = p.sintomas();
}

/**
 COMPLEJIDAD: o(1) es constante solo hay asignaciones y acceso pero no recorrido a una lista
*/
void GestionAdmisiones::siguiente(CodigoPaciente& codigo) const {
    if(ordenLlegada.esVacia()) throw ENoHayPacientes();
    codigo = ordenLlegada.primero();
}

/**
 COMPLEJIDAD: O(1) es constante solo hay acceso pero no recorrido a una lista
*/
bool GestionAdmisiones::hay_pacientes() const {  
  return !ordenLlegada.esVacia();
}

/**
 COMPLEJIDAD: Determina y justifica aquí la complejidad de la operación
*/
void GestionAdmisiones::elimina(CodigoPaciente codigo) {
    if(pacientes.contiene(codigo)){
        auto it = ordenLlegada.begin();
        while(it!= ordenLlegada.end()){
            if(it.elem() == codigo){
                ordenLlegada.eliminar(it);
                break;
            }
            it.next();
        }
        pacientes.borra(codigo);
    }

}
   
