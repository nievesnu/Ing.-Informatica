#include "diccionario.h"
#include <iostream>
#include <vector>
#include <string>

class Buscador{
    private:
    Diccionario<string, string> documentos;
    int ultimo_id;

    public:
    Buscador(){}
    int indexar(const string contenido);
    vector<int> buscar(const string& termino);
    string consultar(int id);
};
