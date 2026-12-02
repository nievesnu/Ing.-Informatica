#include <iostream>
#include <cmath>
#include "set_tree.h"

using namespace std;


int suma(const SetTree<int> &set) {
    
}
 
int main() {
    SetTree<int> conjunto;
    for (int i = 0; i < 10; i++) {
        conjunto.insert(pow(2, i));
    }

    cout << "La suma es: " << suma(conjunto) << endl;
    return 0;
}