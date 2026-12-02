/**
  NOMBRE Y APELLIDOS:
  USUARIO JUEZ:
*/

#include "paqueteria.h"

/**
o(1)
*/
Paqueteria::Paqueteria() {
   
}

/**
 COMPLEJIDAD: o(1)
*/
void Paqueteria::recepciona_paquete(IdPaquete id, string dir, float peso) {
    if (paquete.contiene(id)) throw EPaqueteDuplicado();
    pair <string, float> registro(dir, peso);
    paquete.inserta(id, registro);
    listaPaquetes.pon_final(id);
}

/**
 COMPLEJIDAD: O(logn)
*/
void Paqueteria::info_paquete(IdPaquete id, string& dir, float& peso) const {
    pair <string, float> registro;
    if (paquete.contiene(id))
   {
    registro = paquete.valorPara(id);
    dir = registro.first;
    peso = registro.second;
   }else throw EPaqueteInexistente();    

}

/**
 COMPLEJIDAD: o(1)
*/
bool Paqueteria::hay_paquetes() const {
    return !listaPaquetes.esVacia();
}

/**
 COMPLEJIDAD: Determina y justifica aqu� la complejidad de la operaci�n
*/
void Paqueteria::primero_en_fila(IdPaquete& id) const {
    if(listaPaquetes.esVacia()) throw ENingunPaqueteEnEspera();
    id = listaPaquetes.primero();    
}

/**
 COMPLEJIDAD: o(1)
*/
void Paqueteria::nuevo_camion(float peso) {
    listaCamiones.pon_final(peso);
}

/**
 COMPLEJIDAD: O(1)
*/
void Paqueteria::primer_camion(float& peso) const {
    if(listaCamiones.esVacia())throw ENingunCamionEnEspera();
    peso = listaCamiones.primero();
}

/**
 COMPLEJIDAD: O(n)
*/
void Paqueteria::elimina(IdPaquete id) {
    paquete.borra(id);
    
    for (auto i = listaPaquetes.begin(); i != listaPaquetes.end(); i.next())
    {
       if (i.elem() == id) {
        i = listaPaquetes.eliminar(i); 
        return;
       }
    }
}

/**
 COMPLEJIDAD: O(n) O(logn)
*/
Lista<IdPaquete> Paqueteria::carga_camion() {
    if(listaCamiones.esVacia()) throw EErrorCarga();
    Lista<IdPaquete> resul;    
    for (auto i = listaPaquetes.begin(); i != listaPaquetes.end(); i.next())
    {
        float camion = listaCamiones.primero();
        camion =- paquete.valorPara(i.elem()).second;
        if (camion > 0) {
            resul.pon_final(i.elem());
            paquete.borra(i.elem());
            listaPaquetes.quita_ppio();
        }else{
            listaCamiones.quita_ppio();
            return resul;
        } 
    }
    return resul;
}


   
