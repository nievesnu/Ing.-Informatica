// ¿A qué hora pasa el próximo tren?
// ---------------------------------
// Estructuras de datos
//Nieves Núñez Ugena
#include <iostream>
#include <cassert>
#include <vector>
#include <iomanip>

using namespace std;


class Hora {
    // ...
private:
    int total_segundos; 

public:
    Hora() : total_segundos(0) {}

    Hora(int h, int m, int s) {
        total_segundos = h * 3600 + m * 60 + s;
    }

    bool operator<(const Hora& otra) const {
        return this->total_segundos < otra.total_segundos;
    }

    friend istream& operator>>(istream& is, Hora& hora);
    friend ostream& operator<<(ostream& os, const Hora& hora);
};


//Lectura: HH:MM:SS
istream& operator>>(istream& is, Hora& hora) {
    int h, m, s;
    char c; //:
    if (is >> h >> c >> m >> c >> s) {
        hora.total_segundos = h * 3600 + m * 60 + s;
    }
    return is;
}

//Escritura: HH:MM:SS
ostream& operator<<(ostream& os, const Hora& hora) {
    int h = hora.total_segundos / 3600;
    int m = (hora.total_segundos % 3600) / 60;
    int s = hora.total_segundos % 60;
    
    os << setfill('0') << setw(2) << h << ":"
       << setfill('0') << setw(2) << m << ":"
       << setfill('0') << setw(2) << s;
    return os;
}

bool tratar_caso() {
    int num_trenes, num_consultas;
    cin >> num_trenes >> num_consultas;
    
    if (num_trenes == 0 && num_consultas == 0) {
        return false;
    }
    
    vector<Hora> trenes(num_trenes);
    for (int i = 0; i < num_trenes; ++i) {
        cin >> trenes[i];
    }
    
    for (int i = 0; i < num_consultas; ++i) {
        Hora consulta;
        cin >> consulta;
        
        auto it = lower_bound(trenes.begin(), trenes.end(), consulta);
        
        if (it != trenes.end()) {
            cout << *it << "\n";
        } else {
            cout << "NO\n";
        }
    }
    cout << "---\n";
    return true;
}
int main() {
    while(tratar_caso()) { }
    return 0;
}
