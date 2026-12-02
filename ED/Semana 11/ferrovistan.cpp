/*
 * ---------------------------------------------------------------
 *                 ESTRUCTURAS DE DATOS - EXAMEN FINAL
 * ---------------------------------------------------------------
 *                            Ejercicio 3
 * ---------------------------------------------------------------
 *
 * IMPORTANTE: Para realizar este ejercicio solo es necesario
 * modificar el código contenido entre las etiquetas <answer>
 * y </answer>. Toda modificación fuera de esas etiquetas no se
 * tendrá en cuenta para la corrección.
 *
 * ---------------------------------------------------------------
 */

//@ <answer>

// Nombre y apellidos: ________________________________________

//@ </answer>

//@ <answer>
#include <iostream>
#include <stdexcept>
#include <cassert>
#include <fstream>
#include <vector>
#include <string>
#include <utility>
#include <unordered_map>
#include <map>
#include <set>

// Añade los #include que necesites
//@ </answer>

using namespace std;

//@ <answer>

// Implementa los métodos pedidos dentro de la clase.
// No te olvides del coste de cada método.

class Ferrovistan
{
public:
  // coste de o(1) pq es una insercion de solo el nombre en el unordered map
  void nueva_linea(const string &nombre)
  {
    auto it = lineas.find(nombre);
    if (it != lineas.end())
      throw domain_error("Linea existente");
    lineas[nombre];
  }
  // coste de o(logn) n num estaciones en linea. busqueda de estacion y linea en respectivos unord es o(1)
  void nueva_estacion(const string &linea, const string &nombre, int posicion)
  {
    auto it_linea = lineas.find(linea);
    if (it_linea == lineas.end()) throw domain_error("Linea no existente");

    auto it_est = estaciones.find(nombre);
    if (it_est != estaciones.end() && it_est->second.count(linea)) throw domain_error("Estacion duplicada en linea");
    
    if (it_linea->second.count(posicion)) throw domain_error("Posicion ocupada");

    lineas[linea][posicion] = nombre;
    estaciones[nombre][linea] = posicion;
  }

  void eliminar_estacion(const string &estacion)
  {
    auto it = estaciones.find(estacion);
    if (it == estaciones.end()) throw domain_error("Estacion no existente");
    for (const auto &pos : it->second){
      const string &linea_afectada = pos.first;
      int pos_linea = pos.second;
      lineas[linea_afectada].erase(pos_linea);
    }
    estaciones.erase(estacion);
  }

  vector<string> lineas_de(const string &estacion) const{
    vector<string> res;
    auto it = estaciones.find(estacion);
    if (it == estaciones.end()) throw domain_error("Estacion no existente");
    set<string> ordenadas;
    for (const auto &pos : it->second){
     ordenadas.insert(pos.first);
    }
    return vector<string>(ordenadas.begin(), ordenadas.end());
  }

  string proxima_estacion(const string &linea, const string &estacion) const{
  
    string proxima = "";

    auto it_linea = lineas.find(linea);
    if (it_linea == lineas.end()) throw domain_error("Linea no existente");

    auto it_est = estaciones.find(estacion);
    if (it_est == estaciones.end() || !it_est->second.count(linea)) throw domain_error("Estacion no existente"); //no hace falta comprobar q la tenga la linea pq si no existe la linea no la puede tener
    if(it_est->second.count(linea)){
      int pos = it_est->second.at(linea);
      auto it_proxima = it_linea->second.upper_bound(pos);
      if (it_proxima == it_linea->second.end()) {
        throw domain_error("Fin de trayecto");
      }
      proxima = it_proxima->second;
    }
    return proxima;
  }

private:
  // Implementación privada
  unordered_map<string, map<int, string>> lineas;// nombre_linea -> posicion, nombre_estacion
  unordered_map<string, unordered_map<string, int>> estaciones; //nombre_estacion -> nombre_linea, posicion

};

//---------------------------------------------------------------
// No modificar nada por debajo de esta línea
// -------------------------------------------------------------
//@ </answer>

bool tratar_caso()
{
  Ferrovistan f;
  string operacion;
  cin >> operacion;

  if (cin.eof())
    return false;

  while (operacion != "FIN")
  {
    try
    {
      if (operacion == "nueva_linea")
      {
        string nombre;
        cin >> nombre;
        f.nueva_linea(nombre);
      }
      else if (operacion == "nueva_estacion")
      {
        string linea;
        cin >> linea;
        string nombre;
        cin >> nombre;
        int posicion;
        cin >> posicion;
        f.nueva_estacion(linea, nombre, posicion);
      }
      else if (operacion == "eliminar_estacion")
      {
        string estacion;
        cin >> estacion;
        f.eliminar_estacion(estacion);
      }
      else if (operacion == "lineas_de")
      {
        string estacion;
        cin >> estacion;
        vector<string> lineas = f.lineas_de(estacion);
        cout << "Lineas de " << estacion << ":";
        for (const string &linea : lineas)
        {
          cout << " " << linea;
        }
        cout << "\n";
      }
      else if (operacion == "proxima_estacion")
      {
        string linea;
        cin >> linea;
        string estacion;
        cin >> estacion;
        string proxima = f.proxima_estacion(linea, estacion);
        cout << proxima << "\n";
      }
    }
    catch (exception &e)
    {
      cout << "ERROR: " << e.what() << "\n";
    }
    cin >> operacion;
  }
  cout << "---\n";
  return true;
}

int main()
{
#ifndef DOMJUDGE
  std::ifstream in("sample3.in");
  auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

  while (tratar_caso())
  {
  }

#ifndef DOMJUDGE
  std::cin.rdbuf(cinbuf);
  // Descomentar si se trabaja en Windows
  // system("PAUSE");
#endif
  return 0;
}