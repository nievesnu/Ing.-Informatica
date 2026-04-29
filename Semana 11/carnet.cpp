#include <iostream>
#include <stdexcept>
#include <unordered_map>
#include <set>
#include <vector>

using namespace std;

constexpr int MAX_PUNTOS = 15;

class CarnetPuntos {
public:
  CarnetPuntos() { }
    /*añade un nuevo conductor identificado por su dni (un string), con 15 puntos. En caso de que el DNI 
    esté duplicado, la operación lanza una excepción std::domain_error con mensaje Conductor duplicado.*/
    void nuevo(const string &dni) { //el costo es constante O(1)
        if (conductor.count(dni)) //O(1)
        {
            throw domain_error("Conductor duplicado");
        }
        
        conductor[dni]= 15;//O(1)
        puntos_cuantos[15]++; //O(1) 
        //como no hay entrada con el quince crea una y la inicializa a 0 y luego lo incrementa
        //si ya existe solo lo incrementa
    }

    /*le resta puntos a un conductor tras una infracción. Si a un conductor se le
    quitan más puntos de los que tiene, se quedará con 0 puntos. En caso de que el conductor no
    exista, lanza una excepción std::domain_error con mensaje Conductor inexistente.*/
    void quitar(const string &dni, int puntos) {
        
        /*
        if (!conductor.count(dni)) //miro si la persona está
        {
            throw domain_error("Conductor inexistente"); //en caso de q no excepcion
        }
        //hago un puntero al diccionario para modificarlo sin tener que acceder todo el rato al diccionario
        int &puntos_persona = conductor[dni]; 
        puntos_cuantos[puntos_persona]--;
        puntos_persona -=puntos;
        if (puntos_persona < 0 ) puntos_persona = 0;
        puntos_cuantos[puntos_persona]++;
        
        conductor.at(dni) = conductor[dni] ? si
        Preguntar si esto se puede hacer
        int &p = conductor.at(dni);
        p -= puntos;
        if (p < 0) p = 0;
        puntos_cuantos[p]++;
        
        if (conductor.at(dni) > 0)
        {
            conductor.at(dni) -= puntos;
            if(conductor.at(dni) < 0) conductor.at(dni) = 0;
        }
        */ 
       
        int &p = buscar_conductor(dni);
        puntos_cuantos[p]--; //O(1) 
        p -= puntos;
        if (p < 0) p = 0;
        puntos_cuantos[p]++; //O(1) 
    }

    /*devuelve los puntos actuales de un conductor. En caso de que el conductor no
    exista, lanza una excepción std::domain_error con mensaje Conductor inexistente.*/
    int consultar(const string &dni) const {
       const int &p = buscar_conductor(dni); //costo O(1)
       return p;        
    }

    /*devuelve cuántos conductores tienen un determinado número de puntos. En caso de que 
    el número de puntos no esté entre0y 15 lanza una excepción std::domain_error con mensaje Puntos no validos.*/
    int cuantos_con_puntos(int puntos) const {
        if (puntos < 0 || puntos >15) throw domain_error("Puntos no validos"); 
        if (puntos_cuantos.count(puntos))
        {
            return puntos_cuantos.at(puntos);
        }else{
            return 0;
        }
        //puntos_cuantos[puntos] es lo mismo que puntos_cuantos.at(puntos) 
        //pero da error pq los corchetes no son un metodo constante pq pueden modificar el dicc
        //y ademas esta funcion (cuantos_con_puntos) es constante solo puede llamar a metodos constantes
    }

  
private:
    unordered_map<string, int> conductor;
    unordered_map<int, int> puntos_cuantos; //cuantos conductores tienen 3 puntos por ejemplo
    /*
    if (conductor.count(dni))
    {
        return conductor.at(dni);
    }else{
        throw domain_error("Conductor inexistente");
    }*/
    const int &buscar_conductor(const string &dni) const { //este tiene una referencia constante
        auto it = conductor.find(dni); //O(1) // conductor.find(dni) devuleve un iterador a esa persona
        if (it == conductor.end())  throw domain_error("Conductor inexistente");
        return it->second;
    }
    
    int &buscar_conductor(const string &dni) {
        auto it = conductor.find(dni); //O(1) // conductor.find(dni) devuleve un iterador a esa persona
        if (it == conductor.end())  throw domain_error("Conductor inexistente");
        return it->second;
    }
};

bool tratar_caso() {
  CarnetPuntos cp;
  string operacion;
  cin >> operacion;

  if (cin.eof()) return false;

  while (operacion != "FIN") {
    try {
      if (operacion == "nuevo") {
        string dni; cin >> dni;
        cp.nuevo(dni);
      } else if (operacion == "quitar") {
        string dni; cin >> dni;
        int num; cin >> num;
        cp.quitar(dni, num);
      } else if (operacion == "consultar") {
        string dni; cin >> dni;
        int result = cp.consultar(dni); //asignar primero el metodo a una variable
        cout << "Puntos de " << dni << ": " << result << endl; //llamar al result no a la funcion pq peta con excepciones
      } else if (operacion == "cuantos_con_puntos") {
        int p; cin >> p;
        int result = cp.cuantos_con_puntos(p);
        cout << "Con " << p << " puntos hay " << result << endl;
      }
    } catch (exception &e) { //importante el &
      cout << "ERROR: " << e.what() << endl;
    }
    cin >> operacion;
  }

  cout << "---\n";

  return true;
}

int main() {
  while (tratar_caso()) { }
  return 0;
}
