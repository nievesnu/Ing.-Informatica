// Una tarde de sábado
// -------------------
// Estructuras de datos
//Nieves Núñez Ugena
#include <iostream>
#include <cassert>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;


class Hora {
    // ...
private:
    int total_segundos;

public:
    Hora() { total_segundos = 0; }
    
    // Constructor directo usando segundos
    Hora(int segundos) { total_segundos = segundos; }

    int get_segundos() const { return total_segundos; }

    void set_segundos(int h, int m, int s) {
        total_segundos = h * 3600 + m * 60 + s;
    }

    bool operator<(const Hora& otra) const {
        return this->total_segundos < otra.total_segundos;
    }

    //suma dos horas
    Hora operator+(const Hora& otra) const {
        int suma_segundos = this->total_segundos + otra.total_segundos;
        if (suma_segundos >= 86400) { //si dura mas de un dia el intervalo error
            throw range_error("La suma excede las 24 horas.");
        }
        return Hora(suma_segundos);
    }
};

//Lectura: HH:MM:SS
istream& operator>>(istream& is, Hora& hora) {
    int h, m, s;
    char c; //:
    if (is >> h >> c >> m >> c >> s) {
        hora.set_segundos(h,m,s);
    }
    return is;
}

//Escritura: HH:MM:SS
ostream& operator<<(ostream& os, const Hora& hora) {
    int total = hora.get_segundos();
    int h = total / 3600;
    int m = (total % 3600) / 60;
    int s = total % 60;
    os << setfill('0') << setw(2) << h << ":"
       << setfill('0') << setw(2) << m << ":"
       << setfill('0') << setw(2) << s;
    return os;
}

class Pelicula {
private:
    Hora finalizacion;
    string titulo;

public:
    Pelicula() {}

    void set_datos(const Hora& inicio, const Hora& duracion, const string& t) {
        titulo = t;
        finalizacion = inicio + duracion;
    }

    Hora get_finalizacion() const { return finalizacion; }
    string get_titulo() const { return titulo; }

    bool operator<(const Pelicula& otra) const {
        if (this->finalizacion < otra.finalizacion) return true;
        if (otra.finalizacion < this->finalizacion) return false;
        return this->titulo < otra.titulo;
    }
};

bool tratar_caso() {
    // Devuelve false si se ha leido la marca de fin
    // de entrada. Devuelve true en caso contrario
    int num_peliculas;
    cin >> num_peliculas;
    
    if (num_peliculas == 0) return false;
    
    vector<Pelicula> cartelera(num_peliculas);
    
    for (int i = 0; i < num_peliculas; ++i) {
        Hora inicio, duracion;
        string titulo;
        
        cin >> inicio >> duracion;
        
        cin.get(); 
        getline(cin, titulo);
        
        cartelera[i].set_datos(inicio, duracion, titulo);
    }
    
    sort(cartelera.begin(), cartelera.end());
    
    for (int i = 0; i < num_peliculas; ++i) {
        cout << cartelera[i].get_finalizacion() << " " << cartelera[i].get_titulo() << "\n";
    }
    
    cout << "---\n";
    return true;
}

int main() {
    while(tratar_caso()) { }
    return 0;
}
