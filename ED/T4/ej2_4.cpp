#include "ej2_4.h"
#include <iostream>

int Buscador::indexar(const string contenido){
    ultimo_id++;
    documentos.inserta(to_string(ultimo_id), contenido);
    return ultimo_id;
}

vector<int> Buscador::buscar(const string& termino) {
    vector<int> resultados;
    for (int id = 1; id <= ultimo_id; id++) {
        string contenido;
        try {
            contenido = documentos.valorPara(to_string(id));
            if (contenido.find(termino) != string::npos) {
                resultados.push_back(id);
            }
        } catch (EClaveErronea&) {
            // Documento no encontrado, continuar
        }
    }
    return resultados;
}

string Buscador::consultar(int id) {
    try {
        return documentos.valorPara(to_string(id));
    } catch (EClaveErronea&) {
        return "Documento no encontrado";
    }
}

int main() {
    Buscador buscador;
    int id1 = buscador.indexar("Este es un documento de prueba con palabras clave");
    int id2 = buscador.indexar("Otro documento con contenido interesante");

    std::vector<int> encontrados = buscador.buscar("palabras");
    std::cout << "Documentos encontrados: ";
    for (int id : encontrados) {
        std::cout << id << " ";
    }
    std::cout << std::endl;

    std::cout << "Consulta del documento 1: " << buscador.consultar(id1) << std::endl;

    return 0;
}
