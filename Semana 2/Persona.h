/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ---------------------------------------------------
 *              Manuel Montenegro Montes
 *              Facultad de Informática
 *         Universidad Complutense de Madrid
 * ---------------------------------------------------
 */

/*
 * Definición e implementación de la clase Persona.
 *
 * Ahora se guarda el atributo Fecha en el heap, y se
 * accede mediante un puntero.
 *
 * Para liberar la fecha ahora se requiere un destructor.
 */


#ifndef __PERSONA_H
#define __PERSONA_H

#include "Fecha.h"
#include <string>

class Persona {
public:
  Persona(std::string nombre, int dia, int mes, int anyo)
      : nombre(nombre), fecha_nacimiento(new Fecha(dia, mes, anyo)) {}

  ~Persona() { delete fecha_nacimiento; }

  Persona(const Persona &p)
      : nombre(p.nombre), fecha_nacimiento(new Fecha(*p.fecha_nacimiento)) {}

  void set_nombre(const std::string &nombre) { this->nombre = nombre; }
  void set_fecha_nacimiento(int dia, int mes, int anyo) {
    fecha_nacimiento->set_dia(dia);
    fecha_nacimiento->set_mes(mes);
    fecha_nacimiento->set_anyo(anyo);
  }

  void imprimir() {
    std::cout << "Nombre: " << nombre << std::endl;
    std::cout << "Fecha de nacimiento: ";
    fecha_nacimiento->imprimir();
    std::cout << std::endl;
  }

private:
  std::string nombre;
  Fecha *fecha_nacimiento;
};

#endif

/*
#include "Persona.h"

void modificar_copia(Persona p) { //constructor de copia
  p.set_nombre("Berta");
  p.set_fecha_nacimiento(10, 10, 2010);
}

int main() {
  Persona p("David", 15, 3, 1979);
  p.imprimir();
  modificar_copia(p);
  p.imprimir();

  Persona p1("MARIA", 1, 3, 1222);
  p1.imprimir();
  Persona p2 = p1; //con esto no se llama al constructor de copia
  p2.imprimir();
  Persona p2(p1);
  p2.imprimir();

  return 0;
}
*/