//vamos a mirar cuantas veces aparece una palabra en una frase con un diccionario

#include <iostream>
#include <map>


using namespace std;

int main(){
    string palabra;
    map <string, int> diccionario;
    cin >> palabra;
    while(!cin.eof()){
        diccionario.at(palabra)++;
    }
}