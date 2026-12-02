#include "guindows.h"

// Constructor: crea un planificador vacío
Planificador::Planificador() {
}

// Añade un proceso lanzado por el usuario, con descripción y ruta
// Devuelve su identificador 
tPid Planificador::an_proceso(const Usuario& usuario, const Descripcion& descripcion, const Ruta& ruta) {
    Proceso p = {usuario,descripcion,ruta};
    tPid pid = siguiente_pid;
    siguiente_pid++;

    procesos.inserta(pid, p);
    cola_fifo.pon_final(pid);

    return pid;
}

// Devuelve el identificador del primer proceso en espera de ejecución
tPid Planificador::pid_siguiente() const {
    if (cola_fifo.esVacia()) throw EListaVacia();
    return cola_fifo.primero();
}

// Ejecuta el siguiente proceso (FIFO)
void Planificador::ejecuta() {
    if(cola_fifo.esVacia()) return;

    tPid pid = cola_fifo.primero();
    cola_fifo.quita_ppio();
    procesos.borra(pid);
}

// Devuelve la información asociada a un proceso por su pid
Proceso Planificador::detalles(tPid pid) const {
    if(!procesos.contiene(pid)) throw EIDnoexiste();
    return procesos.valorPara(pid);
}

// Termina un proceso dado su pid
void Planificador::termina(tPid pid) {
    if (!procesos.contiene(pid)) return;

    auto it = cola_fifo.begin();
    while (it != cola_fifo.end()) {
        if (it.elem() == pid) {
            cola_fifo.eliminar(it);
            break;
        }
        it.next();
    }
    
    procesos.borra(pid);        
}

// Devuelve el número de procesos pendientes de ejecución
unsigned int Planificador::num_procesos() const {
    return cola_fifo.longitud();
}
