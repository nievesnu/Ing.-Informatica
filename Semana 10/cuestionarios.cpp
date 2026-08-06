// Cuestionarios aleatorios
// ------------------------
// Estructuras de datos


// Utiliza las clases de la STL de C++ para este problema
// Añade los #include que creas necesarios

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;


// 
// Implementa a continuación la función que trata un caso de prueba.
// Devuelve false si, en lugar de un caso de prueba, se encuentra la marca
// de fin de la entrada (0 0 0), o true en caso contrario.
//

bool tratar_caso() {
    int N, A, P;
    if (!(cin >> N >> A >> P) || (N == 0 && A == 0 && P == 0)) return false;

    unordered_map<string, vector<pair<string, string>>> examenes; //preguntas y alumno respuestas correctas 
    unordered_map<string, int> aciertos_alumnos; //alumno y aciertos

    for (int i = 0; i < N; i++)
    {
        string nombre;
        cin >> nombre;
        aciertos_alumnos[nombre] = 0;
        for (int j = 0; j < A; j++)
        {
            string id, r;
            cin >> id >> r;
            examenes[id].push_back({nombre, r});
        }
    }
    for (int j = 0; j < P; j++)
    {
        string id, r;
        cin >> id >> r;
        if (examenes.count(id))
        {
            for (const auto& alumno : examenes[id])//importaante q el recorrido sea de una pregunta eso se hace con examen[id]
            {
               string nombre = alumno.first;
               string res = alumno.second;
               if (res == r) aciertos_alumnos[nombre]++;
            }
        }
    }

    int aprobados = 0;
    for (const auto& par : aciertos_alumnos)
    {
        if(par.second == A) aprobados++;
    }
    
    cout << aprobados << endl;

    return true;  
}


int main() {  
  while (tratar_caso()) {  }

  return 0;
}
