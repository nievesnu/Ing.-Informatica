/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ---------------------------------------------------
 *              Facultad de Informática
 *         Universidad Complutense de Madrid
 * ---------------------------------------------------
 */

#include <iostream>
#include <stdexcept>
#include <cassert>
#include <fstream>
#include <vector>
#include <utility>
#include <unordered_map>
#include <map>

using namespace std;

class ConteoVotos {
public:
    /*Registra un nuevo estado en el sistema, con el nombre y número de compromisarios pasados como parámetro. 
    Si ya existía un estado registrado con el mismo nombre, se lanzará una excepción de tipo 
    std::domain_error con el mensaje Estado ya existente. Puedes suponer que num_compromisarios > 0.*/
    void nuevo_estado(const string &nombre, int num_compromisarios) { //o(1) es insercion en un unordered map
      if (estados.count(nombre)) throw domain_error("Estado ya existente");   
      InfoEstado ie;
      ie.num_compromisarios = num_compromisarios;
      ie.ganador = "";
      ie.num_votos_g = 0;
      estados[nombre] = ie;
    }

    /*Suma num_votos a la cantidad de votos recibida por el partido dentro del estado indicado como parámetro. 
    Si el estado no estaba registrado previamente en el sistema, se lanzará una excepción
    std::domain_error con el mensaje Estado no encontrado. Puedes suponer que num_votos > 0.*/
    void sumar_votos(const string &estado, const string &partido, int num_votos) { //o(1) es insercion en un unordered map
     auto it = buscar_estado(estado); 
      InfoEstado &ie = it->second;

      ie.partido_votos[partido] += num_votos;

      if(ie.partido_votos[partido] > ie.num_votos_g){
        ie.num_votos_g = ie.partido_votos[partido]; //comprobar luego q partido era el anterior
        
        if (partido != ie.ganador){
          string antiguo_ganador = ie.ganador;
          ie.ganador = partido;
          if (antiguo_ganador != ""){
            votos_acumulados[antiguo_ganador] -= ie.num_compromisarios;
            if(votos_acumulados[antiguo_ganador] == 0){
              votos_acumulados.erase(antiguo_ganador);
            }
          }
          votos_acumulados[ie.ganador] += ie.num_compromisarios;
        }
      }
    }
    
    /*Devuelve el nombre del partido que más votos ha obtenido en el estado indicado. 
    Puedes suponer (sin necesidad de comprobarlo en tu código) que el estado ha recibido previamente al menos un
    voto para algún partido político, y que el partido mayoritario tiene un número de votos estrictamente mayor que 
    los partidos restantes; es decir, no hay empates. Si el estado indicado no estaba registrado previamente 
    en el sistema, se lanzará una excepción std::domain_error con el mensaje Estado no encontrado.*/
  string ganador_en(const string &estado) const {
    return buscar_estado(estado)->second.ganador;   // O(1) es una consulta y buscar es o(1)
  }

    /*Devuelve una lista de los partidos que han obtenido al menos un compromisario en alguno de
    los estados. Cada elemento de la lista es un par (nombre, num_total), donde nombre es el nombre
    del partido, y num_total es la suma total de compromisarios que ha obtenido en todo el país.
    La lista debe estar ordenada alfabéticamente según el nombre del partido. Puedes suponer (sin
    necesidad de comprobarlo en el código) que todos los estados registrados en el sistema tienen
    un partido ganador, es decir, que no hay empate en ninguno de ellos.*/
    vector<pair<string,int>> resultados() const { //o(p) siendo p el numero de partidos diferentes del pais
      vector<pair<string, int>> res;
      for (const auto &par : votos_acumulados) {
        res.push_back(par);
      }
      return res;
    }

private:
    struct InfoEstado{
        int num_compromisarios;
        unordered_map<string, int> partido_votos;
        string ganador;
        int num_votos_g;
    };
    unordered_map<string, InfoEstado> estados; //estado y numero de comisarios
    map<string, int> votos_acumulados;
    unordered_map<string, InfoEstado>::const_iterator buscar_estado(const string &estado) const { //este tiene una referencia constante
      auto const &it = estados.find(estado); //O(1) // conductor.find(dni) devuleve un iterador a esa persona
      if (it == estados.end())  throw domain_error("Estado no encontrado");
      return it;
    }
    
    unordered_map<string, InfoEstado>::iterator buscar_estado(const string &estado) {
      auto it = estados.find(estado); //O(1) // conductor.find(dni) devuleve un iterador a esa persona
      if (it == estados.end())  throw domain_error("Estado no encontrado");
      return it;
    }
};


bool tratar_caso() {
  string comando;
  cin >> comando;
  if (cin.eof()) return false;

  ConteoVotos cv;

  while (comando != "FIN") {
    try {
      if (comando == "nuevo_estado") {
        string estado;
        int num_compromisarios;
        cin >> estado >> num_compromisarios;
        cv.nuevo_estado(estado, num_compromisarios);
      } else if (comando == "sumar_votos") {
        string estado;
        string partido;
        int num_votos;
        cin >> estado >> partido >> num_votos;
        cv.sumar_votos(estado, partido, num_votos);
      } else if (comando == "ganador_en") {
        string estado;
        cin >> estado;
        string ganador  = cv.ganador_en(estado);
        cout << "Ganador en " << estado << ": " << ganador << "\n";
      } else if (comando == "resultados") {
        for (const auto &[partido, num_comp] : cv.resultados()) {
          cout << partido << " " << num_comp << "\n";
        }
      }
    } catch (std::exception &e) {
      cout << e.what() << "\n";
    }
    cin >> comando;
  }

  cout << "---\n";
  return true;
}

int main() {
#ifndef DOMJUDGE
  std::ifstream in("sample.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

  while (tratar_caso()) {  }

#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
  // Descomentar si se trabaja en Windows
  // system("PAUSE");
#endif
  return 0;
}