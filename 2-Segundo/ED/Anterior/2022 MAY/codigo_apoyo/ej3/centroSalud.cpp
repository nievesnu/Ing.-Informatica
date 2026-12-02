/**
  NOMBRE Y APELLIDOS:
  USUARIO DE DOMJUDGE USADO EN EL EXAMEN:
*/

#include "centroSalud.h"

#include <iostream>
using namespace std;


/**
 COMPLEJIDAD: Determina y justifica aquí la complejidad de la operación

*/
CentroSalud::CentroSalud() {
	// A IMPLEMENTAR

}


/**
 COMPLEJIDAD: Determina y justifica aquí la complejidad de la operación

*/
void CentroSalud::annadir_medico(tNumColegiado num_colegiado, tNumPacientes num_pacientes) {
	// A IMPLEMENTAR

}


/**
 COMPLEJIDAD: Determina y justifica aquí la complejidad de la operación

*/
void CentroSalud::annadir_paciente(tCodigoPaciente codigo_id, tNombre nombre, tNumColegiado num_colegiado) {
	 // A IMPLEMENTAR

}


/**
 COMPLEJIDAD: Determina y justifica aquí la complejidad de la operación

*/
bool CentroSalud::citar(tCodigoPaciente codigo_id) {
	// A IMPLEMENTAR

}


/**
 COMPLEJIDAD: Determina y justifica aquí la complejidad de la operación

*/
const Lista<tCodigoPaciente>& CentroSalud::citados(tNumColegiado num_colegiado) const {
	// A IMPLEMENTAR

}


/**
 COMPLEJIDAD: Determina y justifica aquí la complejidad de la operación

*/
bool CentroSalud::cancelar_cita(tCodigoPaciente codigo_id) {
	// A IMPLEMENTAR

}


/**
 COMPLEJIDAD: Determina y justifica aquí la complejidad de la operación

*/
Lista<Codigo_y_Nombre> CentroSalud::vinculados(tNumColegiado num_colegiado) const {
    // A IMPLEMENTAR

}

