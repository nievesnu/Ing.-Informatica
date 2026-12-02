#include "list_array.h"
#include <iostream>
#include <list>

int contar_caracteres(const ListArray<string> &l1) {
    int suma = 0;
    for (int i = 0; i < l1.size(); i++) {
        suma += l1[i].length();
    }
    return suma;
}

int contar_caracteres_lista(const ListArray<string> &l2) {
    int suma = 0;
    for (int i = 0; i < l2.size(); i++) {
        suma += l2.at(i).length();
    }
    return suma;
}

int main() {

    ListArray<string> l1, l2, l3(3), l4, l5, l6, l7, l8(3), l9, l10;

    // l1
    l1.push_back("Javier");
    l1.push_back("Simona");
    l1.push_back("Jerry");

    // l2
    l2.push_back("David");
    l2.push_back("Maria");
    l2.push_back("Elvira");

    // l3
    l3.push_back("Javier");
    l3.push_back("Simona");
    l3.push_back("Jerry");

    // l4
    l4.push_back("David");
    l4.push_back("Maria");
    l4.push_back("Eugenio");

    // l6
    l6.push_back("David");
    l6.push_back("Maria");
    l6.push_back("Elvira");

    // l8
    l8.push_back("Javier");
    l8.push_back("Simona");
    l8.push_back("Jerry");

    // l9
    l9.push_back("David");
    l9.push_back("Maria");
    l9.push_back("Eugenio");


    // =========================================================
    // PRUEBA 1 - Referencia inválida tras resize
    // =========================================================

    string &javier1 = l1.at(0);

    l1.push_back("David");

    // POSIBLE ERROR:
    // Si push_back redimensiona el array interno,
    // javier1 queda apuntando a memoria inválida.

    javier1 = "Javier Francisco";

    cout << "Antes de actualizar: ";
    l1.display();
    cout << endl;

    l1.update(2, "Bertoldo");

    cout << "Despues de actualizar: ";
    l1.display();
    cout << endl;

    // =========================================================
    // PRUEBA 2 - Modificación segura usando at()
    // =========================================================

    string &m1 = l2.at(1);
    m1 = "Manuel";

    l2.display();
    cout << endl;

    cout << contar_caracteres_lista(l2) << endl;

    // =========================================================
    // PRUEBA 3 - Referencia válida si no hay resize
    // =========================================================

    string &javier2 = l3.at(0);

    l3.push_back("David");

    // En este caso podría ser seguro si la capacidad inicial era suficiente.

    javier2 = "Javier Francisco";

    cout << l3 << endl;

    // =========================================================
    // PRUEBA 4 - Copia profunda y alteraciones
    // =========================================================

    l5 = l4;

    l5.front() = "Pepe"; //sustituye el primer elemento de la lista por la cadena "Pepe".
    l5.back() = "Ultimo"; //sustituye el último elemento de la lista por la cadena "Ultimo"
    l5.at(3) = "Tercero"; // sustituye el elemento 3 de la lista por la cadena "Tercero"

    l4.display();
    cout << endl;

    l5.display();
    cout << endl;

    // =========================================================
    // PRUEBA 5 - Operador []
    // =========================================================

    l7 = l6;

    l7[1] = "Manuel";

    cout << l6 << " " << l7 << endl;

    // =========================================================
    // PRUEBA 6 - Referencia con operador []
    // =========================================================

    string &javier3 = l8[0];

    l8.push_back("David");

    // MISMO PROBLEMA:
    // Si hay resize, la referencia queda inválida.

    javier3 = "Javier Francisco";

    cout << l8 << endl;

    // =========================================================
    // PRUEBA 7 - Otra copia profunda
    // =========================================================

    l10 = l9;

    l10.front() = "Pepe";

    cout << l9 << endl;
    cout << l10 << endl;

    return 0;
}