/*
0.1 – Planificación de horarios (B)
Supongamos que queremos planificar las actividades de un congreso. 
Cada actividad tiene una duración diferente. 
Para almacenar la duración de cada una de ellas utilizamos el siguiente tipo de datos:
using Duracion = int;
De este modo, una duración se expresa mediante un número entero que indica una cantidad de segundos determinada. 
Si no conoces la palabra clave using en C++, posiblemente sí conozcas typedef. 
La declaración anterior es equivalente a lo siguiente:
typedef int Duracion;
Por otro lado, el congreso también tiene una duración máxima, 
y queremos saber si hay tiempo susiciente para poder abarcar todas las actividades propuestas. 
Supongamos que tenemos una lista con las duraciones de cada una de estas actividades, y que también sabemos la duración del congreso.
Implementa la siguiente función:
bool caben_todas(
const vector<Duracion> &duracion_actividades,
const Duracion &duracion_congreso
);
Esta función recibe el listado con la duración de las actividades, la duración máxima del congreso y debe devolver true si el tiempo ocupado por todas las actividades es menor o igual
que la duración del congreso, o false en caso contrario.
*/

#include <iostream>
#include <vector>

using namespace std;
using Duracion = int;

bool caben_todas(const vector<Duracion> &duracion_actividades, const Duracion &duracion_congreso);

bool caben_todas(const vector<Duracion> &duracion_actividades, const Duracion &duracion_congreso){
    bool caben = true; //preguntar si esto está bien por la vaina esa de no devolver true ni false o si hay que hacer otra funcion
    Duracion total = 0;
    for (int i = 0; i < duracion_actividades.size(); i++)
    {
        total += duracion_actividades[i]; 
    }
    if(duracion_congreso < total) caben = false;
    return caben;
}

int main() {
    vector<Duracion> actividades = {3600, 1800, 5400}; // 1h, 30min, 1h30
    Duracion congreso = 10800; // 3h

    if (caben_todas(actividades, congreso)) {
        cout << "Todas las actividades caben en el congreso." << endl;
    } else {
        cout << "No hay suficiente tiempo para todas las actividades." << endl;
    }

    return 0;
}