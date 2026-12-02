#include <string>
#include <vector>
#include <iostream>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>

using Estudiante = std::string;
using Curso = std::string;
using namespace std;

class Academia {
public:
  //busqueda en unordered map costo o(1)
  void anyadir_curso(const std::string &nombre, int numero_plazas) {
    if(catalogo.count(nombre)) throw domain_error("Curso ya existente");
    catalogo[nombre] = {numero_plazas, set<Estudiante>()};
  }
 //eliminar en unordered map costo o(1)
  void eliminar_curso(const Curso &curso) {
    // Implementar
    if(!catalogo.count(curso)) throw domain_error("Curso no existente"); //esto no lo hace
    catalogo.erase(curso);
  }

  //o(1) acceso al set y al pair es un metodo constante por lo q coste cte tambn
  int plazas_libres(const Curso &curso) const {
   auto it = catalogo.find(curso);
        if (it == catalogo.end()) throw domain_error("Curso no existente"); 
        return it->second.first - it->second.second.size(); //como me gusta hacerlo todo junto con lo sencillito q es asignar un int al primero y otro al segundo y restar
  }

//es unordered la busqueda es o(1), el acceso a plazas libres tambn pero la insercion en el set es o(logn) siendo n el total de estudiantes y este es el costo total
  void matricular_en_curso(const Estudiante &est, const Curso &curso) {
        if(!catalogo.count(curso)) throw domain_error("Curso no existente");
        if(plazas_libres(curso) == 0) throw domain_error("No hay plazas disponibles");
        
        auto &estudiantes = catalogo[curso].second;
        if(estudiantes.count(est) > 0)  throw domain_error("Estudiante ya matriculado");
        estudiantes.insert(est); 
  }  
//este es o(n) los find son o(1) pero el copiar del set al vector tiene costo o(n) lineal siendo n los estudiantes del set del pair del valor del unordered map
  std::vector<Estudiante> estudiantes_matriculados(const Curso &curso) const {
    // Implementar
    auto it = catalogo.find(curso);
    if (it == catalogo.end()) throw domain_error("Curso no existente");
    
    const auto &estudiantes_set = it->second.second; //el set ya está ordenado 
        
    return std::vector<Estudiante>(estudiantes_set.begin(), estudiantes_set.end());
  }

  
private:
  // Añadir los atributos y métodos auxiliares necesarios
    unordered_map<Curso, pair<int, set<Estudiante>>> catalogo;
    //map<Estudiante, unordered_set<Curso>> matriculas; //estudiante - curso INNECESARIO TRAS REVISION 

};


using namespace std;

int main() {
  Academia ac;

  ac.anyadir_curso("Introducción a la rubismática", 20);
  ac.anyadir_curso("Fundamentos de pastificio", 2);
  ac.matricular_en_curso("Genaro Pérez", "Introducción a la rubismática");
  ac.matricular_en_curso("Santiago Carvajal", "Introducción a la rubismática");
  ac.matricular_en_curso("Mireia Casado", "Introducción a la rubismática");

  ac.matricular_en_curso("Genaro Pérez", "Fundamentos de pastificio");

  cout << ac.plazas_libres("Introducción a la rubismática") << endl;
  for (const Estudiante &e: ac.estudiantes_matriculados("Introducción a la rubismática")) {
    cout << e << endl;
  }

  return 0;
}