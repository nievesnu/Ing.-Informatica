// Oficinas de empleo
// ------------------
// Estructuras de datos

// Añade los #include que creas necesarios

#include <iostream>
#include <fstream>
#include <vector>
#include <list>
#include <map>
#include <unordered_map>

using namespace std;


class OficinaEmpleo {
public:

//coste o(logE) E es el número de empleos que tiene la persona 
  void altaOficina(const string &nombre, const string &empleo) {
    auto &empleos_persona = personas[nombre]; 
    auto it = empleos_persona.find(empleo); //o(logE)

    //Si NO lo tiene lo añadimos
    if (it == empleos_persona.end()) {
        
        empleos[empleo].push_back(nombre); //añadimos a la persona al final de la lista de ese empleo
        
        // Obtenemos el iterador al último elemento que acabamos de insertar
        // Usamos prev(empleos[empleo].end()) porque end() apunta "al final del todo",
        auto it_lista = prev(empleos[empleo].end());
        empleos_persona[empleo] = it_lista;//o(logE) guardamos la persona la relación: empleo -> iterador
    }
  } 
    //coste o(PlogE) P cantidad de empleos E num total empleos
  string ofertaEmpleo(string empleo) {
    auto it = empleos.find(empleo);
    if (it == empleos.end()) throw domain_error("No existen personas apuntadas a este empleo");

    string x = it->second.front();

    auto &empleos_persona = personas[x];

    for (auto &par : empleos_persona) { 
    //ayudada por gemini a mi se me habia olvidado borrar a la persona del resto de empleos
        string e = par.first; //persona
        auto it_lista = par.second; //posición en la lista de ese empleo

        //borramos a la persona de la lista de ese empleo en O(1)
        empleos[e].erase(it_lista);

        if (empleos[e].empty()) empleos.erase(e);
    }

    personas.erase(x);
    return x;
  }
  //o(E) lineal con respecto al num de empleos de la persona 
  vector<string> listadoEmpleos(string persona) {
    auto it = personas.find(persona);
    if (it == personas.end()) throw domain_error(" Persona inexistente");

    vector<string> resultado;
    for (const auto &par : it->second) {
        resultado.push_back(par.first);
    }

    return resultado;
  }

private:
  // ...
    
    unordered_map<string, list<string>> empleos; // El orden de la lista representa la antigüedad (la primera es la más antigua).
    unordered_map<string,  map<string, list<string>::iterator>> personas;
};



bool tratar_caso() {
  OficinaEmpleo oe;
  string comando;
  cin >> comando;

  if (cin.eof()) return false;

  while (comando != "FIN") {
    try {
      if (comando == "altaOficina") {
        string nombre, empleo;
        cin >> nombre >> empleo;
        oe.altaOficina(nombre, empleo);
      } else if (comando == "ofertaEmpleo") {
        string empleo;
        cin >> empleo;
        string persona = oe.ofertaEmpleo(empleo);
        cout << empleo << ": " << persona << "\n";
      } else if (comando == "listadoEmpleos") {
        string persona;
        cin >> persona;
        vector<string> empleos = oe.listadoEmpleos(persona);
        cout << persona << ":";
        for (const string &e : empleos) {
          cout << " " << e;
        }
        cout << "\n";
      }
    } catch (std::exception &e) {
      cout << "ERROR: " << e.what() << "\n";
    }
    cin >> comando;
  }
  cout << "---\n";
  
  return true;
}

int main() {
  while (tratar_caso()) {  }

  return 0;
}
