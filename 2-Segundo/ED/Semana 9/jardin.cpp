#include <iostream>
#include <cassert>
#include <map>
#include <vector>
using namespace std;

bool tratar_caso() {
    int C, N, M;
    if (!(cin >> C >> N >> M)) return false;

    if (C == 0 && N == 0 && M == 0) {
        return false;
    }

    map<int, int> despachos; // clave = num despacho, valor = num de empleados (-1 si es JEFE)

    for (int i = 0; i < N; i++) {
        int desp_elegido;
        cin >> desp_elegido; 

        int actual = desp_elegido;
        int restantes = 1; 

        while (restantes > 0) {
            bool tiene_jefe = (despachos.count(actual) && despachos[actual] == -1);

            if (!tiene_jefe) { 
                int ocupados = despachos[actual]; //si no existe map devuelve 0 
                int espacio_libre = C - ocupados;
                if (espacio_libre > 0) {
                    if (restantes <= espacio_libre) {
                        despachos[actual] += restantes;
                        restantes = 0;
                    } else {
                        despachos[actual] = C;
                        restantes -= espacio_libre;
                    }
                }
            }
            actual++; 
        }
    }

    for (int i = 0; i < M; i++) {
        int desp_elegido;
        cin >> desp_elegido;
        
        if (despachos.count(desp_elegido)) { //si el despacho asignado está ocupado OUT
            int ant = despachos[desp_elegido];
            despachos.erase(desp_elegido); //se vacía el despacho

            if (ant == -1) { //ant = jefe
                int actual = desp_elegido + 1;
                while (despachos.count(actual) && despachos[actual] == -1) {
                    actual++;
                }
                if (despachos.count(actual) && despachos[actual] > 0) {
                    int emp_reubicar = despachos[actual];
                    despachos[actual] = -1;
                    
                    int act_emp = actual + 1;
                    while (emp_reubicar > 0) {
                        if (!despachos.count(act_emp) || despachos[act_emp] != -1) {
                            int esp = C - despachos[act_emp];
                            if (esp > 0) {
                                if (emp_reubicar <= esp) {
                                    despachos[act_emp] += emp_reubicar;
                                    emp_reubicar = 0;
                                } else {
                                    despachos[act_emp] = C;
                                    emp_reubicar -= esp;
                                }
                            }
                        }
                        act_emp++;
                    }
                } else {
                    despachos[actual] = -1;
                }
            } else if (ant > 0) { 
                int actual = desp_elegido + 1;   
                int restantes = ant;

                while (restantes > 0) {
                    bool tiene_jefe = (despachos.count(actual) && despachos[actual] == -1);

                    if (!tiene_jefe) { 
                        int ocupados = despachos[actual];
                        int espacio_libre = C - ocupados;

                        if (espacio_libre > 0) {
                            if (restantes <= espacio_libre) {
                                despachos[actual] += restantes;
                                restantes = 0;
                            } else {
                                despachos[actual] = C;
                                restantes -= espacio_libre;
                            }
                        }
                    }
                    actual++;
                }
            }
        }
        despachos[desp_elegido] = -1; //jefe se queda con el despacho og
    }

    for (auto const& [despacho, estado] : despachos) { 
        if (estado == -1) {
            cout << despacho << " JEFE\n";
        } else if (estado > 0) {
            cout << despacho << " " << estado << "\n";
        }
    }
    cout << "---\n";

    return true; 
}

int main() {  
    while (tratar_caso()) { }
    return 0;
}