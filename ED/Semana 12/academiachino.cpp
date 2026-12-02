// Academia de Chino
// -----------------
// Estructuras de datos

// Añade los #include que creas necesarios

#include <iostream>
#include <fstream>
#include <vector>
#include <list>
#include <unordered_map>
#include <set>


using namespace std;


class AcademiaChino {
public:

  AcademiaChino() :  grupos(8) {} 

  //coste o(1) insercion y busqueda en unordered map
  void nuevo_estudiante(const std::string &dni, int grupo) {
    auto it_e = estudiante.find(dni);
    if(it_e != estudiante.end()) throw domain_error("Estudiante existente");

    if (grupo < 1 || grupo > 6) throw std::domain_error("Grupo incorrecto");
    
    grupos[grupo].push_back(dni);
    estudiante[dni] = grupo;
  }

  //coste o(1) insercion y busqueda en unordered map y push back en vector
  int grupo_estudiante(const std::string &dni) const {
    auto it_e = estudiante.find(dni);
    if(it_e == estudiante.end()) throw domain_error("Estudiante no existente");
    if(it_e->second == 7) throw domain_error("Estudiante graduado");
    int grupo = it_e->second;
    return grupo;
  }

  //coste o(1) no toco el set solo inserto ordenadamente
  void promocionar(const std::string &dni) {
    auto it_e = estudiante.find(dni);
    if(it_e == estudiante.end()) throw domain_error("Estudiante no existente");
    if(estudiante[dni] == 7) throw domain_error("Estudiante ya graduado");
    
    int g = it_e->second;
    
    if (g == 6) {
        it_e->second = 7;      
        grad.insert(dni);       
    } else {
        int nuevo_grupo = g + 1;
        it_e->second = nuevo_grupo;
        grupos[nuevo_grupo].push_back(dni);
    }

  }
//es o(n) pq la recorre y n es el num elems ded la lista
  list<std::string> graduados() const {
    return {grad.begin(), grad.end()};
  }

  //coste o(1) devuelve la lista igual es o(n) pq la recorre y n es el num elems ded la lista
  std::string novato(int grupo) const {
    if (grupo < 1 || grupo > 6) throw std::domain_error("Grupo incorrecto");
    if(grupos[grupo].empty()) throw std::domain_error("Grupo vacio");
   
    return grupos[grupo].back();
  }
  
  
private:    
  // ...
  vector<list<string>> grupos;
  unordered_map<string, int> estudiante;
  set<string> grad;
};



bool tratar_caso() {
  AcademiaChino ac;
  string comando;
  cin >> comando;
  if (cin.eof()) return false;

  while (comando != "FIN") {
    try {
      if (comando == "nuevo_estudiante") {
        string dni;
        int grupo;
        cin >> dni >> grupo;
        ac.nuevo_estudiante(dni, grupo);
      } else if (comando == "grupo_estudiante") {
        string dni;
        cin >> dni;
        int grupo = ac.grupo_estudiante(dni);
        cout << dni << " esta en el grupo " << grupo << "\n";
      } else if (comando == "promocionar") {
        string dni;
        cin >> dni;
        ac.promocionar(dni);
      } else if (comando == "graduados") {
        list<string> graduados = ac.graduados();
        cout << "Lista de graduados:";
        for (const string &s: graduados) {
          cout << " " << s;
        }
        cout << "\n";
      } else if (comando == "novato") {
        int grupo;
        cin >> grupo;
        string novato = ac.novato(grupo);
        cout << "Novato de " << grupo << ": " << novato << "\n";
      }
    } catch (std::domain_error &e) {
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