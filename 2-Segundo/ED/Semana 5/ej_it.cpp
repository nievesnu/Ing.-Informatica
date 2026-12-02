#include <string>
#include <cctype>
#include <iostream>

using namespace std;

void string_to_upper(string &str) {
    
    for (auto it = str.begin(); it != str.end(); ++it) {
        *it = toupper(*it);
    }
}

int main() {
    string cadena = "prueba";
    string_to_upper(cadena);

    cout << cadena << endl;
}