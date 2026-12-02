/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 *      EXAMEN FINAL - CONVOCATORIA EXTRAORDINARIA
 * ---------------------------------------------------
 */

/*
 * MUY IMPORTANTE: Para realizar este ejercicio solo puedes modificar el
 * código contenido entre las etiquetas <answer> y </answer>. Toda
 * modificación fuera de esas etiquetas no se tendrá en cuenta para la
 * corrección.
 *
 * Tampoco esta permitido modificar las líneas que contienen las etiquetas
 * <answer> y </answer>, obviamente :-)
 */  


//@ <answer>
/*  
  Apellidos y nombre: ____________________________________
*/
//@ </answer>


#include <iostream>
#include <fstream>
#include <stdexcept>
// Añade los #include que necesites, aunque estén fuera de las etiquetas
// <answer> y </answer>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <list>


using namespace std;

//@ <answer>
//---------------------------------------------------------------
// Modificar a partir de aquí
// --------------------------------------------------------------
class Camping {
private:
    // info_personas: persona -> {{parcela, dia}, es_titular}
    unordered_map<string, pair<pair<int, int>, bool>> info_personas;
    
    // reservas: "parcela_dia" -> {titular, lista_espera}
    unordered_map<string, pair<string, list<string>>> reservas;
    
    // ocupacion_por_dia: dia -> conjunto ordenado de parcelas ocupadas
    unordered_map<int, set<int>> ocupacion_por_dia;

    // Función auxiliar para generar una clave única por parcela y día
    string generar_clave(int parcela, int dia) const {
        return to_string(parcela) + "_" + to_string(dia);
    }

public:
    // Coste: O(1) promedio.
    void nueva_reserva(const string &persona, int parcela, int dia) {
        if (info_personas.count(persona)) {
            throw domain_error("Persona ya ha reservado");
        }

        string clave = generar_clave(parcela, dia);
        
        if (reservas.count(clave)) {
            // Ya hay un titular, va a la lista de espera (segundo elemento del par)
            reservas[clave].second.push_back(persona);
            info_personas[persona] = {{parcela, dia}, false};
        } else {
            // Parcela libre, pasa a ser titular (primer elemento del par)
            reservas[clave] = {persona, list<string>()};
            info_personas[persona] = {{parcela, dia}, true};
            ocupacion_por_dia[dia].insert(parcela);
        }
    }

    // Coste: O(log P) en el peor de los casos por el borrado en el set.
    void cancelar_reserva(const string &persona) {
        auto it_persona = info_personas.find(persona);
        if (it_persona == info_personas.end() || !it_persona->second.second) {
            throw domain_error("No es titular de ninguna reserva");
        }

        int parcela = it_persona->second.first.first;
        int dia = it_persona->second.first.second;
        string clave = generar_clave(parcela, dia);

        info_personas.erase(it_persona); 

        auto &info_reserva = reservas[clave];
        if (!info_reserva.second.empty()) {
            // El siguiente en la cola pasa a ser el titular
            string nuevo_titular = info_reserva.second.front();
            info_reserva.second.pop_front();
            info_reserva.first = nuevo_titular;
            
            // Actualizamos su estado a titular (true)
            info_personas[nuevo_titular].second = true;
        } else {
            // Parcela completamente libre para ese día
            reservas.erase(clave);
            ocupacion_por_dia[dia].erase(parcela);
            if (ocupacion_por_dia[dia].empty()) {
                ocupacion_por_dia.erase(dia);
            }
        }
    }

    // Coste: O(1) promedio.
    string quien_reserva(int parcela, int dia) const {
        string clave = generar_clave(parcela, dia);
        auto it = reservas.find(clave);
        if (it == reservas.end()) {
            throw domain_error("Parcela no reservada");
        }
        return it->second.first; // Retorna el titular
    }

    // Coste: O(n) donde n es el número de días a extender.
    bool puede_extender_reserva(const string &persona, int n) const {
        auto it_persona = info_personas.find(persona);
        if (it_persona == info_personas.end() || !it_persona->second.second) {
            throw domain_error("No es titular de ninguna reserva");
        }

        int parcela = it_persona->second.first.first;
        int dia_origen = it_persona->second.first.second;

        for (int i = 1; i <= n; ++i) {
            string clave = generar_clave(parcela, dia_origen + i);
            if (reservas.count(clave)) {
                return false; 
            }
        }
        return true;
    }

    // Coste: O(log P) donde P es el número de parcelas ocupadas ese día.
    int menor_distancia_vecinos(const string &persona) const {
        auto it_persona = info_personas.find(persona);
        if (it_persona == info_personas.end() || !it_persona->second.second) {
            throw domain_error("No es titular de ninguna reserva");
        }

        int parcela = it_persona->second.first.first;
        int dia = it_persona->second.first.second;

        auto it_dia = ocupacion_por_dia.find(dia);
        if (it_dia == ocupacion_por_dia.end() || it_dia->second.size() <= 1) {
            return -1;
        }

        const auto &conjunto_parcelas = it_dia->second;
        auto it_actual = conjunto_parcelas.find(parcela);
        
        int min_dist = -1;

        // Vecino de la derecha
        auto it_der = next(it_actual);
        if (it_der != conjunto_parcelas.end()) {
            min_dist = *it_der - parcela - 1;
        }

        // Vecino de la izquierda
        if (it_actual != conjunto_parcelas.begin()) {
            auto it_izq = prev(it_actual);
            int dist_izq = parcela - *it_izq - 1;
            if (min_dist == -1 || dist_izq < min_dist) {
                min_dist = dist_izq;
            }
        }

        return min_dist;
    }
};
//---------------------------------------------------------------
// No modificar por debajo de esta línea
// --------------------------------------------------------------
//@ </answer>



// Función para tratar un caso de prueba.

bool tratar_caso() {
  string operacion;
  cin >> operacion;

  if (cin.eof()) return false;

  Camping cp;
  
  while (operacion != "FIN") {
    try {
      if (operacion == "nueva_reserva") {
        string nombre;
        int parcela, dia;
        cin >> nombre >> parcela >> dia;
        cp.nueva_reserva(nombre, parcela, dia);
        cout << "OK\n";
      } else if (operacion == "cancelar_reserva") {
        string nombre;
        cin >> nombre;
        cp.cancelar_reserva(nombre);
        cout << "OK\n";
      } else if (operacion == "quien_reserva") {
        int parcela, dia;
        cin >> parcela >> dia;
        string nombre = cp.quien_reserva(parcela, dia);
        cout << "(" << parcela << ", " << dia << ") reservada por " << nombre << '\n';
      } else if (operacion == "puede_extender_reserva") {
        string nombre;
        int num_dias;
        cin >> nombre >> num_dias;
        bool puede = cp.puede_extender_reserva(nombre, num_dias);
        cout << nombre << (puede ? " " : " no ") << "puede extender la reserva " << num_dias << " dias\n";
      } else if (operacion == "menor_distancia_vecinos") {
        string nombre;
        cin >> nombre;
        int dist = cp.menor_distancia_vecinos(nombre);
        if (dist == -1) {
          cout << "INFINITO\n";
        } else {
          cout << dist << '\n';
        }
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
  
  // Llamamos tantas veces a `tratar_caso` hasta que devuelva `false`
  while (tratar_caso()) { }

  // Comenta esto también si has comentado lo anterior.
#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
#endif
  return 0;
}

