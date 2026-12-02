#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

#ifndef _EJ1_H
#define _EJ1_H

class EDivisionPorCero {};  // clase excepción para la operación parcial /

class Conjunto {
    static const int MAX = 50;
    int _tam;
    int _elementos[MAX];
public:
    // Constructor
    Conjunto();

    // inserta un elemento (mutadora)
    // parcial: si se intenta insertar más de MAX elementos, error (debido a la limitación de tamaño del tipo representante). Devuelve si hay error o no. 
    bool inclusion(int e);
    // elimina un elemento (mutadora)
    // parcial: si e no pertenece, error. Devuelve si hay error o no.´
    bool exclusion(int e);
    // si el elemento pertenece al conjunto, devuelve 'true' (observadora)
    bool pertenencia(int e) const;
    // indica si el conjunto está vacío (observadora)
    bool esVacio() const;
    // crea un conjunto con un elemento y de tama;o 1
    Conjunto unitario(int e);
    //devuelve el cardinal del conjunto
    int cardinal() const;
    //operaciones de combinación de conjuntos: unión, intersección, diferencia)
    Conjunto unido(const Conjunto& uno);
    Conjunto interseccion(const Conjunto& uno);
    Conjunto diferencial(const Conjunto& uno);
    //dos conjuntos son iguales_ sobrecarga de ==
    bool Conjunto::operator==(Conjunto& uno) const;    
};

#endif