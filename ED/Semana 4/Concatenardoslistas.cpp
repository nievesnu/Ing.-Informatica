#include "list_array.h"
template<typename T>
ListArray<T> flatten(ListArray<ListArray<T>> list) {
    ListArray<T> result;
    for (int i = 0; i < list.size(); i++) {
        for (int j = 0; j < list[i].size(); j++) {
            result.push_back(list[i][j]);
        }
    }
    return result;
}

using namespace std;

int main() {
    ListArray<ListArray<int>> lista;
    for (int i = 0; i < 5; i++) {
        ListArray<int> intermedia;
        for (int j = 0; j < i; j++) {
            intermedia.push_back(j);
        }
        lista.push_back(intermedia);
    }
    cout << lista << endl;
    cout << flatten(lista) << endl;
}