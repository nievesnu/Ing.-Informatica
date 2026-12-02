/*
0.1 – Planificación de horarios (A)

Supongamos que queremos planificar las actividades de un congreso.
Cada actividad tiene una duracion diferente
Para almacenar la udracion de cada una de ellas utilizaremos el siguiente tipo de datos:
struct Duracion{
    int dias;
    int horas;
    int minutos;
    int segundos;
};
Por otro lado, el congreso tambien tiene una duracion máxima 
y queremos saber si hay tiempo para poder abarcar todas las actividades propuestas
Supongamos que tenemos una lista con las duraciones de cada una de estas actividades y que tambien sabemos la duracion del congreso
implementa:
bool caben_todas(
    const vector<Duracion>&duracion_actividades,
    const Duracion &duracion_congreso);

Esta funcion recibe un listado con la duracion de las actividades, la duracion maxima del congreso
y debe devolver true si el tiempo ocupado por todas las actividades es menor o igual que la duracion del congreso
o false en caso contrario
*/

#include <iostream>
#include <vector>

using namespace std;

struct Duracion {
    int dias;
    int horas;
    int minutos;
    int segundos;
};

bool caben_todas(const vector<Duracion>&duracion_actividades, const Duracion &duracion_congreso){
    int max = duracion_congreso.size();
    int sum = 0;
    int sumaCongreso = 0;

    sumaCongreso += duracion_congreso.dias * 3600 * 24;
    sumaCongreso += duracion_congreso.horas * 24;
    sumaCongreso += duracion_congreso.minutos * 60;
    sumaCongreso += duracion_congreso.segundos;

    for (int i = 0; i < duracion_actividades.size(); i++)
    {
       suma += duracion_actividades[i].dias * 3600 * 24;
       suma += duracion_actividades[i].horas * 24;
       suma += duracion_actividades[i].minutos * 60;
       suma += duracion_actividades[i].segundos;
    }
    
    if(suma > sumaCongreso){
        return false;
    }

    return true;
}