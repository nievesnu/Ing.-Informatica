/**
  NOMBRE Y APELLIDOS:
  USUARIO JUEZ:
*/

#ifndef _paqueteria_H
#define _paqueteria_H

#include "lista.h"  
#include <string>
#include "DiccionarioHash.h"
using namespace std;

// clases para las excepciones
class EPaqueteDuplicado {};

class EPaqueteInexistente {};

class ENingunPaqueteEnEspera {};

class ENingunCamionEnEspera {};

class EErrorCarga {};

// tipo identificador paquete
typedef unsigned int IdPaquete;

class Paqueteria {
public:
   Paqueteria();
   void recepciona_paquete(IdPaquete id, string dir, float peso);
   void info_paquete(IdPaquete id, string& dir, float& peso) const;
   void primero_en_fila(IdPaquete& id) const;
   void nuevo_camion(float peso);
   void primer_camion(float& peso) const;
   void elimina(IdPaquete id);
   bool hay_paquetes() const;
   Lista<IdPaquete> carga_camion();
private:
DiccionarioHash<IdPaquete, pair <string, int>> paquete;
Lista<IdPaquete> listaPaquetes;
Lista<float> listaCamiones;

   
};

#endif