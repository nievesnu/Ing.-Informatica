/*
 * ---------------------------------------------------
 * ESTRUCTURAS DE DATOS
 * ---------------------------------------------------
 * Facultad de Informática
 * Universidad Complutense de Madrid
 * ---------------------------------------------------
 */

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

using namespace std;

class Autoescuela
{
public:
  // Constructora: crea una autoescuela vacía
  // Coste: O(1)
  Autoescuela() {}

  // Coste: O(logA) por insercion borrado en map depende de los alumnos asignados al profesor (A)
  void alta(const string &A, const string &P)
  {
    if (info_alumnos.count(A))
    {
      string profe_ant = info_alumnos[A].first;
      int punt = info_alumnos[A].second;
      info_alumnos[A] = {P, punt};
      if (profe_ant != P)
      {
        profesores[profe_ant].erase(A);
        profesores[P][A] = punt;
        info_alumnos[A].first = P;
      }
    }
    else
    {
      info_alumnos[A] = {P, 0};
      profesores[P][A] = 0;
    }
  }

  // Coste: O(1) hace una consulta y como es unordered map no recorre todo el par
  bool es_alumno(const string &A, const string &P) const
  {
    auto it = info_alumnos.find(A);
    if (it == info_alumnos.end())
      return false;

    return it->second.first == P;

    // info_alumnos.at(A).first.find(P); si hago return de esto y no esta no devuelve false sino out of range
    // tambien lo anterior devuelve la pos del indice del profesor paco no sii paco es paco
    // pero esto info_alumnos[A].first.find(P) no se puede pq [A] no es constante
  }

  // Coste: O(1) hace una consulta y como es unordered map no recorre todo el par
  int puntuacion(const string &A) const
  {
    // TODO: Implementar (lanzar std::domain_error si no está matriculado)
    auto it = info_alumnos.find(A);
    if (it == info_alumnos.end())
      throw domain_error("El alumno " + A + " no esta matriculado");
    return it->second.second;
  }

  // Coste: O(logA) hace una consulta y como es map donde actualiza tiene coste logaritmico sobre los alumnos apsignados
  void actualizar(const string &A, int N)
  {
    auto it = info_alumnos.find(A);
    if (it == info_alumnos.end())
      throw domain_error("El alumno " + A + " no esta matriculado");
    it->second.second += N;
    profesores[it->second.first][A] = it->second.second;
  }

  // Coste: O(logA) coste logaritmico sobre los alumnos apsignados al borrar en map
  vector<string> examen(const string &P, int N) const
  {
    vector<string> res;
    auto it = profesores.find(P);
    if (it != profesores.end())
    {
      for (const auto &par : it->second)
      {
        if (par.second >= N)
        {
          res.push_back(par.first);
        }
      }
    }
    return res;
  }

  // Coste: O(A) coste lineal sobre los alumnos apsignados al recorrer en map
  void aprobar(const string &A)
  {
    // TODO: Implementar (lanzar std::domain_error si no está matriculado)
    if (!info_alumnos.count(A))
      throw domain_error("El alumno " + A + " no esta matriculado");
    auto par = info_alumnos[A];
    info_alumnos.erase(A);
    profesores[par.first].erase(A);
  }

private:
  // TODO: Definir aquí las estructuras de datos del TAD
  unordered_map<string, pair<string, int>> info_alumnos;
  unordered_map<string, map<string, int>> profesores;
};

bool tratar_caso()
{
  string comando;
  cin >> comando;
  if (cin.eof())
    return false;

  // ¡CORRECCIÓN CRÍTICA!: La instancia se crea AQUÍ, una vez por caso de prueba.
  Autoescuela autoescuela;

  while (comando != "FIN")
  {
    try
    {
      if (comando == "alta")
      {
        string alumno, profesor;
        cin >> alumno >> profesor;
        autoescuela.alta(alumno, profesor);
      }
      else if (comando == "es_alumno")
      {
        string alumno, profesor;
        cin >> alumno >> profesor;
        if (autoescuela.es_alumno(alumno, profesor))
        {
          cout << alumno << " es alumno de " << profesor << "\n";
        }
        else
        {
          cout << alumno << " no es alumno de " << profesor << "\n";
        }
      }
      else if (comando == "puntuacion")
      {
        string alumno;
        cin >> alumno;
        int pts = autoescuela.puntuacion(alumno);
        cout << "Puntuacion de " << alumno << ": " << pts << "\n";
      }
      else if (comando == "actualizar")
      {
        string alumno;
        int n;
        cin >> alumno >> n;
        autoescuela.actualizar(alumno, n);
      }
      else if (comando == "examen")
      {
        string profesor;
        int n;
        cin >> profesor >> n;
        vector<string> lista = autoescuela.examen(profesor, n);
        cout << "Alumnos de " << profesor << " a examen:\n";
        for (const string &alumno : lista)
        {
          cout << alumno << "\n";
        }
      }
      else if (comando == "aprobar")
      {
        string alumno;
        cin >> alumno;
        autoescuela.aprobar(alumno);
      }
    }
    catch (std::domain_error &e)
    {
      cout << "ERROR\n";
    }
    cin >> comando;
  }

  cout << "---\n";
  return true;
}

int main()
{
#ifndef DOMJUDGE
  std::ifstream in("sample.in");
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