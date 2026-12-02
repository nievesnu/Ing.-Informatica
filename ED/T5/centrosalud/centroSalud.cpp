/**
  NOMBRE Y APELLIDOS:
  USUARIO DE DOMJUDGE USADO EN EL EXAMEN:
*/

#include "centroSalud.h"

#include <iostream>
using namespace std;


/**
 COMPLEJIDAD: O(1) constante

*/
CentroSalud::CentroSalud() {

}


/**
 COMPLEJIDAD: o(n) complejidad de inserta en un diccionario ordednado;

*/
void CentroSalud::annadir_medico(tNumColegiado num_colegiado, tNumPacientes num_pacientes) {
    if(medicos.contiene(num_colegiado)) throw EMedicoExistente();
    Medico m;
    m.numPacientesMax = num_pacientes;
    medicos.inserta(num_colegiado, m);
}


/**
 COMPLEJIDAD: O(n)

*/
void CentroSalud::annadir_paciente(tCodigoPaciente codigo_id, tNombre nombre, tNumColegiado num_colegiado) {
    if(!medicos.contiene(num_colegiado) || pacientes.contiene(codigo_id)) throw EIncorporacionNoAdmitida();
    
    Codigo_y_Nombre paciente;
    paciente.codigo = codigo_id;
    paciente.nombre = nombre;
    
    Medico m;
    m.citados.pon_final(codigo_id);
    m.vinculados.inserta(codigo_id, nombre);

    Paciente p;
    p.nombre = nombre;
    p.numColegiado = num_colegiado;
    p.tieneCita = false;

    medicos.inserta(num_colegiado, m);
    pacientes.inserta(codigo_id, p);

}


/**
 COMPLEJIDAD: O(logn) de contiene
*/
bool CentroSalud::citar(tCodigoPaciente codigo_id) {
    if (!pacientes.contiene(codigo_id)) throw ECitaNoAdmitida();
    Medico m;
    Paciente p;
    
    if (p.tieneCita) return false;
    if (m.citados.longitud() >= m.numPacientesMax) return false;

    m.citados.pon_ppio(codigo_id);
    p.tieneCita = true;
}


/**
 COMPLEJIDAD: o(logn) de valor para

*/
const Lista<tCodigoPaciente>& CentroSalud::citados(tNumColegiado num_colegiado) const {
	if(!medicos.contiene(num_colegiado)) throw EMedicoInexistente();
    return medicos.valorPara(num_colegiado).citados;
}

/**
 COMPLEJIDAD: Determina y justifica aqu� la complejidad de la operaci�n

*/
bool CentroSalud::cancelar_cita(tCodigoPaciente codigo_id) {
	if (!pacientes.contiene(codigo_id)) throw ECancelacionNoAdmitida();
    Medico m;
    Paciente p;

    if (!p.tieneCita) return false;
    
    auto it = m.citados.begin();
    while(it!= m.citados.end()){
        if(p.tieneCita){
            m.citados.eliminar(it);
            break;
        } 
        it.next();
    }
    p.tieneCita = false;
    return true;
}


/**
 COMPLEJIDAD: Determina y justifica aqu� la complejidad de la operaci�n

*/
Lista<Codigo_y_Nombre> CentroSalud::vinculados(tNumColegiado num_colegiado) const {
    if (!medicos.contiene(num_colegiado)) throw EMedicoInexistente();
    Lista<Codigo_y_Nombre> listado;
    Medico m;
    auto it = m.vinculados.begin();
    while(it!= m.vinculados.end()){
        Codigo_y_Nombre c;
        c.codigo = it.clave();
        c.nombre = it.valor();
        listado.pon_final(c);
        it.next();
    }
    return listado;
}

