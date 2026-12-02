
#include <iostream>
#include <map>
#include <set>
#include <unordered_set>
#include <algorithm>
#include <vector>


using namespace std;

int personas(){
    set<string> personas;
    personas.insert("Gerardo");
    personas.insert("Laura");
    personas.insert("Sergio");
    personas.insert("Antonio");

    personas.insert("Gerardo"); //duplicado

    bool esta_sergio = personas.count("Sergio");
    cout << personas.size() <<endl;
    cout << boolalpha << esta_sergio << endl;

    for (const string&s: personas){ 
        cout << s <<endl; //aqui saldran en orden lexicografico pq set esta ordenado
    }
    return 0;
}

int personas2(){
    unordered_set<string> personas;
    personas.insert("Gerardo");
    personas.insert("Laura");
    personas.insert("Sergio");
    personas.insert("Antonio");
    //para poder insertar nombres repetidos habria que usar:
    //multiset<string> personas y asi poder insertar a gerardo dos veces
    personas.insert("Gerardo"); //duplicado

    bool esta_sergio = personas.count("Sergio");
    cout << personas.size() <<endl;
    cout << boolalpha << esta_sergio << endl;

    //con el multiset se puede hacer un:
    // cout >> personas.count("Gerardo") << endl;
    //y te devolveria 2, sin el multiset el count siempre te devolveria 1;

    for (const string&s: personas){
        cout << s <<endl; //aqui NO saldran en orden lexicografico pq set esta ordenado
    }
    return 0;
}

int personas3(){
    map<string, int> personas;
    personas["Francisco"] = 41;
    personas["Gloria"] = 21;
    personas["Alejandro"] = 38;
    personas.insert({"Enrique", 36});
    personas.insert({"Sofia", 26});
    
    for(auto entry: personas){
        cout << entry.first << "->" << entry.second << endl;
    }
    return 0;
}

/*
#include <algorithm>
transform(ini, fin, dest, fun) aplica la funcion al conjunto de elementos contenidos entre ini y fin
y el resultado es copiado a dest
para modificar la lista og utilizar dest = ini
*/
int  main(){
    vector<int> v = {3, 10, 9, 3, 15};
    //devuelve 6, 10, 18, 6, 30 reescribiendo el vector original
    transform(v.begin(), v.end(), v.begin(), [](int x){ return x*2;});

    vector<string> nombres = {"Juan", "Rosario", "Amalia"};
    vector<int> longitudes;
    //devuelve 4, 7, 6 que es la longitud de las palabras
    transform(nombres.begin(), nombres.end(), back_insert_iterator<vector<int>>(longitudes), [](const string &x) { return x.length(); });
    return 0;
}

/*
remove_if*/
