/*
NOMBRE Y APELLIDOS:

USUARIO JUEZ ASIGNADO PARA EL EXAMEN:

*/

#ifndef _mcdonovans_H
#define _mcdonovans_H

#include "lista.h"  
#include <string>  
using namespace std; 

// clases para las excepciones levantadas por las operaciones
class EJornadaIniciada {};  // excepción asociada a inicio_jornada
class EPedidoDuplicado {}; // excepción asociada a registra_pedido
class EPedidoInexistente {};  // excepción asociada a estado_pedido, pedido_preparado y pedido_entregado
class EErrorAsignacion {};  // excepción asociada a pedido_enCamino


typedef unsigned int tIdPedido;  // tipo para el identificador del pedido
typedef string tDireccion; // tipo para la dirección de entrega del pedido
typedef string tMatricula; // tipo para la matrícula de la motocicleta
typedef string tNombre; // tipo para el nombre del rider
enum tEstado {en_preparacion, preparado, en_camino}; // tipo para los estados del pedido

class InfoRider {
public:
    void ponMatricula(tMatricula m) { _m = m; }
    void ponNombre(tNombre n) { _n = n; }
    tMatricula dameMatricula() const { return _m; }
    tNombre dameNombre() const { return _n; }
private:
    tMatricula _m;
    tNombre _n;
};

class InfoPedido {
public:
    void ponId(tIdPedido id) { _id = id; }
    void ponDireccion(tDireccion dir) { _dir = dir; }
    tIdPedido dameId() const { return _id; }
    tDireccion dameDireccion() const { return _dir; }
private:
    tIdPedido _id;
    tDireccion _dir;
};


class Mcdonovans {
public:
   Mcdonovans();
   bool inicio_jornada(const Lista<InfoRider>& lista);
   void registra_pedido(tIdPedido id, tDireccion dir);
   tEstado estado_pedido(tIdPedido id) const;
   bool pedido_preparado(tIdPedido id);
   bool esperando_en_fila() const;
   void pedido_enCamino(InfoRider& ir, InfoPedido& ip);
   bool pedido_entregado(tIdPedido id);
private:  
    /* A completar con los detalles de la representación */

};

#endif