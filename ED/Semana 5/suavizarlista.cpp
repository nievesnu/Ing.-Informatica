// Suavizar una lista
// ------------------

#include <iostream>
#include <list>

using namespace std;

void suavizar(list<int> &l) {
    if (l.empty()) return;

    auto it = l.begin();
    auto sig = next(it);

    while (sig != l.end()) {
        int a = *it;
        int b = *sig;

        if (a == b) { //del repetidos consecutivos
            sig = l.erase(sig);
        }else if (abs(a - b) > 1) { //números crecientes
            if (a < b) {
                it = l.insert(sig, a + 1);
            }
            else { //números decrecientes
                it = l.insert(sig, a - 1);
            }
        }else {
            ++it;
            ++sig;
        }
    }
}

bool tratar_caso() {
    int n;

    if (!(cin >> n))
        return false;

    list<int> l;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        l.push_back(x);
    }

    suavizar(l);

    auto it = l.begin();
    if (it != l.end()) {
        cout << *it;
        ++it;
    }

    while (it != l.end()) {
        cout << " " << *it;
        ++it;
    }

    cout << '\n';

    return true;
}

int main() {
    while (tratar_caso()) { }
    return 0;
}