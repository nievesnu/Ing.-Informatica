#include <iostream>
#include "maptree.h"

using namespace std;

/*esto:    
    if (dicc.contains(palabra)) {
        dicc.at(palabra)++;
    } else {
        dicc.insert({palabra, 1});
    }

es lo mismo que esto: dicc[palabra]++;*/

struct Fecha {
    int dia;
    int mes;
    int anyo;

    Fecha(): dia(1), mes(1), anyo(1970) { }
    Fecha(int dia, int mes, int anyo): dia(dia), mes(mes), anyo(anyo) { }    
};


int main() {
    // Almacenamos en un diccionario una serie de artistas, cada uno
    // con su fecha de nacimiento.
    MapTree<string, Fecha> cumples;
    cumples["Mike Oldfield"] = {15, 3, 1953};
    cumples["Jean-Michel Jarre"] = {24, 8, 1948};
    cumples["Rhys Fulber"] = {10, 10, 1970};
    cumples["Michael Cretu"] = {18, 5, 1957};
    cumples["Suzanne Ciani"] = {4, 6, 1946};

    // ¿Cuándo nació Rhys Fulber?
    cout << "Rhys Fulber nació en el año " << cumples["Rhys Fulber"].anyo << endl;


    // Ahora tenemos otro diccionario, pero al revés. Asocia fechas de nacimiento
    // con artistas.

    // Lee el siguiente código. Cuando lo entiendas, descoméntalo. ¿Qué ocurre?

    MapTree<Fecha, string> cumples_inv;
    cumples_inv[{15, 3, 1953}] = "Mike Oldfield";
    cumples_inv[{24, 8, 1948}] = "Jean-Michel Jarre";
    cumples_inv[{10, 10, 1970}] = "Rhys Fulber";
    cumples_inv[{18, 5, 1957}] = "Michael Cretu";
    cumples_inv[{4, 6, 1946}] = "Suzanne Ciani";
    
    // ¿Quién nació el 15/3/1953?
    cout << "El día 15/3/1953 nació " << cumples_inv[{15, 3, 1953}] << endl;
}   