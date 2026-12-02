#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

bool compararDeportes(const pair<string, int>& a, const pair<string, int>& b) {
    if (a.second != b.second) return a.second > b.second; //si distinto número de alumnos gana el >
    return a.first < b.first; // si = orden alfabético      
}

void resolver() {
    string entrada;
    
    unordered_map<string, unordered_set<string>> hoja; //seporte y alumnos
    unordered_map<string, unordered_set<string>> historial; //si ha estado en otro deporte
    vector<string> lista_deportes; //guardar deportes sin alums
    string deporte = "";

    while (getline(cin, entrada)) {

        if (entrada == "_FIN_") {
          
            unordered_set<string> tramposos;  // alumnos tramposos apuntados en más de un deporte
            for (const auto& par : historial) {
                if (par.second.size() > 1) {
                    tramposos.insert(par.first);
                }
            }
            
            vector<pair<string, int>> resultados;
            for (const auto& d : lista_deportes) {
                int cont = 0;
                for (const auto& alumno : hoja[d]) {
                    if (tramposos.find(alumno) == tramposos.end())  cont++;  //si el alumno no es tramposo
                }
                resultados.push_back({d, cont});
            }

           sort(resultados.begin(), resultados.end(), compararDeportes);

            for (const auto& r : resultados) {
                cout << r.first << " " << r.second << "\n";
            }
            cout << "---\n";

            hoja.clear();
            historial.clear();
            lista_deportes.clear();
            deporte = "";
        } else if (!entrada.empty() && isupper(entrada[0])) { //me aseguro de no acceder a un valor vacio x eso entrada not empty
            deporte = entrada;
            if (hoja.find(deporte) == hoja.end()) {
                hoja[deporte] = unordered_set<string>();
                lista_deportes.push_back(deporte);
            }
        } else {
            // Es un alumno
            if (!deporte.empty()) {
                hoja[deporte].insert(entrada);
                historial[entrada].insert(deporte);
            }
        }
    }
}

int main() {
    // Optimización de la entrada/salida estándar de C++
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    resolver();
    
    return 0;
}