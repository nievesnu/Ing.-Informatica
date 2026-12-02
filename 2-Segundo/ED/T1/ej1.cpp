#include "ej1.h"

using namespace std;
Conjunto::Conjunto() { _tam = 0; }
// O(1)
bool Conjunto::inclusion(int e) {
    bool error = false;
    if (_tam == MAX) error = true;
    else {
        _elementos[_tam] = e;
        _tam ++;
    }
    return error;
}

bool Conjunto::exclusion(int e){ 
    bool esta = false;
    int i = 0;
    while (i < _tam)
        if (_elementos[i]==e){ // pasamos el ultimo elemento a su lugar _elementos[i] =
            _elementos[_tam-1]; _tam --;
            esta = true;
        }
        else i++;
    return !esta;
}
// O(_tam)

bool Conjunto::pertenencia(int e) const {
    bool esta = false;
    int i=0;
    while (i<_tam && !esta){
        esta = _elementos[i]==e;
        i++;
    }
    return esta;
}// O(_tam)

bool Conjunto::esVacio() const{
    return _tam == 0;
}// O(1)

Conjunto Conjunto::unitario(int e) {
    Conjunto uno;
    uno.inclusion(e);
    return uno;
}// O(1)

int Conjunto::cardinal() const{
    return _tam;
}// O(1)

Conjunto Conjunto::unido(const Conjunto& uno){
    Conjunto resultado = *this;
    for (int i = 0; i < uno._tam; i++)
    {
        if (!pertenencia(uno._elementos[i]))
        {
            resultado.inclusion(uno._elementos[i]);
        }        
    }
    return resultado;    
}// O(_tam)

Conjunto Conjunto::interseccion(const Conjunto& uno){
    Conjunto resultado = *this;
    for (int i = 0; i < uno._tam; i++)
    {
        if (pertenencia(_elementos[i]))
        {
            resultado.inclusion(_elementos[i]);
        }        
    }
    return resultado;
}

Conjunto Conjunto::diferencial(const Conjunto& uno){
    Conjunto resultado = *this;
    for (int i = 0; i < uno._tam; i++)
    {
        if (!uno.pertenencia(_elementos[i]))
        {
            resultado.inclusion(_elementos[i]);
        }        
    }
    return resultado;
}

bool Conjunto::operator==(Conjunto& uno) const{
    if (_tam != uno._tam) return false;
    for (int i = 0; i < _tam; i++)
    {
        if (!uno.pertenencia(_elementos[i])) {
            return false;
        }
    }
    return true;    
}//O(n*m)