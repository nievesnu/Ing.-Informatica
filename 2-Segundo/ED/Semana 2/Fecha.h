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
 * Definición e implementación de la clase Fecha, que
 * sirve para almacenar fechas e imprimirlas en formato
 * DD/MM/AAAA
 */

#ifndef __FECHA_H
#define __FECHA_H

#include <iostream>
#include <iomanip>
using namespace std;

class Fecha {
public:
    Fecha(int dia, int mes, int anyo): dia(dia), mes(mes), anyo(anyo) { }
    Fecha(int anyo): Fecha(1, 1, anyo) { }
    

    int get_dia() const { return dia; }
    void set_dia(int dia) { this->dia = dia; }
    int get_mes() const { return mes; }
    void set_mes(int mes) { this-> mes = mes; }
    int get_anyo() const { return anyo; }
    void set_anyo(int anyo) { this -> anyo = anyo; }

    void imprimir() const;

private:    
    int dia;
    int mes;
    int anyo;
};

void Fecha::imprimir() const {
    cout << setfill('0') << setw(2) << dia << "/" 
                << setw(2) << mes << "/" 
                << setw(4) << anyo;
}


#endif

/*
#include "Fecha.h"

int main()  {
    Fecha f1(28, 8, 2038);
    Fecha *f2 = new Fecha(10, 6, 2010);

    cout << "Fecha 1: ";
    f1.imprimir();
    cout << endl;

    cout << "Fecha 2: ";
    f2->imprimir();
    cout << endl;

    delete f2;
}

#include "Fecha.h"
#include <iostream>



int main() {
    Fecha *f1 = new Fecha(28, 8, 2019);
    Fecha *f2 = f1;

    cout << "Antes de modificar f1:" << endl;
    f1->imprimir();
    cout << endl;
    f2->imprimir();
    cout << endl;

    f1->set_dia(1);

    cout << "Después de modificar f1:" << endl;
    f1->imprimir();
    cout << endl;
    f2->imprimir();
    cout << endl;

    delete f1;
    // ¡Ojo! No hacer 'delete f2'

    return 0;
}

#include "Fecha.h"

int main() {
  // 1. Array en la pila, objetos en la pila.
  Fecha fs1[3] = { {2010}, {2011}, {2012} };

  // 2. Array en la pila, objetos en el heap.
  Fecha *fs2[3];
  fs2[0] = new Fecha(2010);
  fs2[1] = new Fecha(2011);
  fs2[2] = new Fecha(2012);

  delete fs2[0];
  delete fs2[1];
  delete fs2[2];

  // 3. Arrays en el heap, objetos en el heap.
  Fecha **fs3 = new Fecha*[3];
  fs3[0] = new Fecha(2010);
  fs3[1] = new Fecha(2011);
  fs3[2] = new Fecha(2012);

  delete fs3[0];
  delete fs3[1];
  delete fs3[2];
  delete[] fs3;

  return 0;
}
*/