#ifndef CAMPING_H
#define CAMPING_H

#include "diccionario.h"
#include "DiccionarioHash.h"
#include "lista.h"
#include <string>
#include <stdexcept>

using namespace std;

class Camping {
public:
    // Formaliza nueva reserva
    void nueva_reserva(const string &persona, int parcela, int dia);

    // Cancela la reserva de una persona
    void cancelar_reserva(const string &persona);

    // Devuelve el titular de una parcela en un día
    string quien_reserva(int parcela, int dia) const;

    // Comprueba si la reserva de una persona se puede extender n días
    bool puede_extender_reserva(const string &persona, int n) const;

    // Calcula la menor distancia a la parcela reservada más cercana
    int menor_distancia_vecinos(const string &persona) const;

private:
    // Titular de cada (parcela, día)
    Diccionario<int, Diccionario<int, string>> reservas;

    // Listas de espera por (parcela, día)
    Diccionario<int, Diccionario<int, Lista<string>>> listas_espera;

    // Información de reservas activas de cada persona (persona → (parcela, día))
    DiccionarioHash<string, pair<int, int>> personas_con_reserva;

    // Información de personas en listas de espera (persona → bool)
    DiccionarioHash<string, bool> personas_en_espera;
};

#endif
