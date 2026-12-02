/* ----------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ----------------------------------------------------
 *   Examen final. Convocatoria ordinaria (mayo 2024)
 *                   Ejercicio 3
 * ----------------------------------------------------
 */

/*
 * MUY IMPORTANTE: Para realizar este ejercicio solo puedes modificar el
 * código contenido entre las etiquetas <answer> y </answer>. Toda
 * modificación fuera de esas etiquetas no está permitida, salvo para añadir
 * directivas #include.
 *
 * Tampoco esta permitido modificar las líneas que contienen las etiquetas
 * <answer> y </answer>, obviamente :-)
 */

//@ <answer>
/*
 * Nombre y apellidos: ____________________________________________
 */
//@ </answer>

#include <iostream>
#include <fstream>
#include <list>
#include <stdexcept>
// Añade los #include que necesites
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <list>

using namespace std;

// ------------------------------------------------------------------
// Modificar a partir de aquí
// ------------------------------------------------------------------
//@ <answer>


class CasaDeobjetos {
public:
  // Implementa las operaciones pedidas en el enunciado. ¡No te olvides del coste!


  CasaDeobjetos() { }
//coste de o(1)
  void nuevo_participante(const string &part, int saldo_inicial) {
    if(participantes.count(part)) throw domain_error("Participante ya existente");
    if(saldo_inicial <= 0) throw domain_error("Saldo inicial no valido");
    InfoParticipante ip;
    ip.saldo = saldo_inicial;
    participantes.insert({part, ip}); 

  }
//coste O(1)
  void nueva_subasta(const string &obj, int puja_min) {
    if(objetos.count(obj)) throw domain_error("Objeto no valido");
    if(puja_min <= 0) throw domain_error("Puja inicial no valida");
    InfoObjeto io;
    io.puja_minima = puja_min;
    io.adjudicado = false;
    objetos.insert({obj, io});
  }
 //coste O(log P) por la insercion en la lista de pujas
  void nueva_puja(const string &part, const string &obj, int cantidad) {
    InfoParticipante &ip = buscar_participante(part);     // O(1)
    InfoObjeto &io = buscar_objeto(obj);                  // O(1)

    if (io.adjudicado) throw domain_error("Objeto no valido");
    if (ip.pujas.count(obj)) throw domain_error("Participante repetido"); // O(1)
    if (cantidad > ip.saldo || cantidad < io.puja_minima) throw domain_error("Cantidad no valida");
    
    list<string> &lista_pujas = io.pujas[cantidad];       // O(log P)
    auto it_lista = lista_pujas.insert(lista_pujas.end(), part);  // O(1)
    ip.saldo -= cantidad;                                 // O(1)
    ip.pujas[obj] = {cantidad, it_lista};                 // O(1)
  }
//coste O(S) s siendo la busqueda de subastas ganadas por el part
  list<string> objetos_ganadas(const string &part) const {
    const InfoParticipante &ip = buscar_participante(part);       // O(1)
    list<string> result(ip.ganadas.begin(), ip.ganadas.end());    // O(S)
    return result;
  }
//coste O(Qlog P) q es el num de pujas del participante y p la cant max de pujas del objeto pujado 
  void abandonar_casa(const string &part) {
        InfoParticipante &ip = buscar_participante(part);       // O(1)
        for (auto &[obj, puja] : ip.pujas) {  
            auto [cantidad, it] = puja;
            objetos[obj].pujas[cantidad].erase(it);               // O(log P), donde P es el número de pujas que ha recibido el objeto
            if (objetos[obj].pujas[cantidad].empty()) {           // O(log P)
                objetos[obj].pujas.erase(cantidad);                 // O(log P)
            }
        }
        participantes.erase(part);                              // O(1)
  }

  string cerrar_subasta(const string &obj) {
    InfoObjeto &io = buscar_objeto(obj);                    // O(1)
    if (io.adjudicado) throw domain_error("Objeto no valido");
    
    bool primero = true;
    string destinatario;

    for (auto &[cantidad, pujadores] : io.pujas) {
      for (const string &pujador : pujadores) {
        if (primero) {
          participantes[pujador].ganadas.insert(obj);     // O(log S)
          destinatario = pujador;
          io.adjudicado = true;
          primero = false;
        } else { //se le devuelve a cada part su cantidad pujada
          participantes[pujador].saldo += cantidad;       // O(1)
        }
        participantes[pujador].pujas.erase(obj);       // O(1)
      }
    }

    if (primero) throw domain_error("Objeto no vendido");

    return destinatario;

  }

private:
  // Añade aquí los atributos y métodos privados que necesites
   struct InfoParticipante {
    int saldo;
    set<string> ganadas;
    // Pujas que ha realizado por los objetos. Para cada objeto obj,
    // pujas[obj] contiene un par {x, it}, donde x es la cantidad pujada
    // e it es un iterador al elemento de la lista objetos[obj].pujas[x]
    unordered_map<string, pair<int, list<string>::iterator>> pujas;

  };

  // Información relativa a los objetos que son subastados
  struct InfoObjeto {
    int puja_minima;
    bool adjudicado;
    // Pujas que ha recibido el objeto, ordenadas de mayor a menor según
    // cantidad. Para cada cantidad x, pujas[x] contiene la lista de
    // participantes que han pujado esa cantidad por ese objeto.
    map<int, list<string>, greater<int>> pujas;
  };

  unordered_map<string, InfoParticipante> participantes;
  unordered_map<string, InfoObjeto> objetos;

  // Devuelve la información de un determinado participante, o lanza
  // excepción en caso de no existir
  // Coste: O(1)
  InfoParticipante & buscar_participante(const string &nombre) {
    auto it = participantes.find(nombre);     // O(1)
    if (it == participantes.end()) {
      throw domain_error("Participante no existente");
    } else {
      return it->second;
    }
  }

  // Devuelve la información de un determinado participante, o lanza
  // excepción en caso de no existir
  // Coste: O(1)
  const InfoParticipante & buscar_participante(const string &nombre) const {
    auto it = participantes.find(nombre);     // O(1)
    if (it == participantes.end()) {
      throw domain_error("Participante no existente");
    } else {
      return it->second;
    }
  }

  // Devuelve la información de un determinado objeto, o lanza
  // excepción en caso de no existir
  // Coste: O(1)
  InfoObjeto & buscar_objeto(const string &nombre) {
    auto it = objetos.find(nombre);         // O(1)
    if (it == objetos.end()) {
      throw domain_error("Objeto no valido");
    } else {
      return it->second;
    }
  }

};

//@ </answer>
// ------------------------------------------------------------------
// No modificar a partir de aquí
// ------------------------------------------------------------------


// Función para tratar un caso de prueba

bool tratar_caso() {
  string operacion;
  cin >> operacion;

  if (cin.eof()) return false;

  CasaDeobjetos cs;

  while (operacion != "FIN") {
    try {
      if (operacion == "nuevo_participante") {
        string part; int saldo;
        cin >> part >> saldo;
        cs.nuevo_participante(part, saldo);
        cout << "OK\n";
      } else if (operacion == "nueva_subasta") {
        string obj; int puja_min;
        cin >> obj >> puja_min;
        cs.nueva_subasta(obj, puja_min);
        cout << "OK\n";
      } else if (operacion == "nueva_puja") {
        string part, obj; int cantidad;
        cin >> part >> obj >> cantidad;
        cs.nueva_puja(part, obj, cantidad);
        cout << "OK\n";
      } else if (operacion == "objetos_ganadas") {
        string part;
        cin >> part;
        list<string> result = cs.objetos_ganadas(part);
        cout << part << " ha ganado:";
        for (const string &part : result) {
          cout << " " << part;
        }
        cout << "\n";
      } else if (operacion == "abandonar_casa") {
        string part;
        cin >> part;
        cs.abandonar_casa(part);
        cout << "OK\n";
      } else if (operacion == "cerrar_subasta") {
        string obj;
        cin >> obj;
        string ganador = cs.cerrar_subasta(obj);
        cout << obj << " ha sido ganado por: " << ganador << "\n";        
      }
    } catch (exception &e) {
      cout << "ERROR: " << e.what() << "\n";
    }
    cin >> operacion;
  }

  cout << "---\n";

  return true;
}

int main() {
  // Si estás ejecutando el programa en tu ordenador, las siguientes líneas
  // redirigiran cualquier lectura de cin al fichero 'sample.in'. Esto es
  // útil para no tener que teclear los casos de prueba por teclado cada vez
  // que ejecutas el programa.
  //
  // Si prefieres teclear los casos de prueba por teclado en tu ordenador,
  // comenta las líneas comprendidas entre los #ifndef y #endif
#ifndef DOMJUDGE
  std::ifstream in("sample3.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

  // Llamamos a `tratar_caso` hasta que se agoten los casos de prueba
  while (tratar_caso()) { }

  // Comenta esto también si has comentado lo anterior.
#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif
  return 0;
}
