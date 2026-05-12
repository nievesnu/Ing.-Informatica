//Decimos que un árbol binario es zurdo si es vacío, o es una hoja, o es un nodo interno en el que
// más de la mitad de sus descendientes están en el hijo izquierdo y, además, ambos hijos son zurdos.

#include <iostream>
#include <utility>
#include <algorithm>
#include "bintree.h"

using namespace std;

//coste es o(n^2): k1(caso base) coste constante,  T(n-1) + k2n +k3
//para que ese no sea su coste lo cambiamos a un pair y así tenemos la recurrencia
//con recurrencia su coste es: costo de llamar hijo iz, costo de llamar hijo der + costo caso base
//T(ni)+T(nd)+k2 su costo es O(n) (lineal con respecto al num de nodos)
template <typename T>
pair <bool, int> es_zurdo_aux(const BinTree<T> &t){
    if (t.empty()) return {true, 0};
    else if (t.left().empty() && t.right().empty()) return {true, 1};
    else{
        auto [zurdo_iz, num_nodos_iz] = es_zurdo_aux(t.left());
        auto [zurdo_der, num_nodos_der] = es_zurdo_aux(t.right());
        return {zurdo_iz && zurdo_der && num_nodos_iz > num_nodos_der, 
                num_nodos_iz + num_nodos_der + 1}; //el num total de nodos, izq + der + 1 (la raiz)
    }    
}

template <typename T>
bool es_zurdo(const BinTree<T> &t){
    return es_zurdo_aux(t).first; //cogemos solo la primera componente
}