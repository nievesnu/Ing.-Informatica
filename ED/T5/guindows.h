#ifndef GUINDOWS_H
#define GUINDOWS_H

#include <string>
#include "DiccionarioHash.h"
#include "lista.h"

using namespace std;

class EIDnoexiste {};


typedef unsigned int tPid;
using Usuario = string; 
using Descripcion = string;
using Ruta = string;

struct Proceso {
    Usuario user;
    Descripcion desc;
    Ruta r;
};

class Planificador {
public:
    Planificador(); // crea

    tPid an_proceso(const Usuario& usuario, const Descripcion& descripcion, const Ruta& ruta); // añade proceso
    tPid pid_siguiente() const; // devuelve el pid del primer proceso
    void ejecuta(); // ejecuta el primer proceso
    Proceso detalles(tPid pid) const; // devuelve detalles del proceso
    void termina(tPid pid); // termina un proceso
    unsigned int num_procesos() const; // número de procesos pendientes

private:
    Lista<tPid> cola_fifo;
    DiccionarioHash<tPid, Proceso> procesos;
    tPid siguiente_pid;
};

#endif // GUINDOWS_H
