// El mayor de cada k elementos
// ----------------------------
// Estructuras de datos

#include <iostream>
#include <deque>

using namespace std;

// Coste: O(N)
// Cada elemento entra y sale de la deque como mucho una vez.
bool tratar_caso() {
    int N, k;

    if (!(cin >> N >> k)) return false;

    deque<pair<int, int>> dq; // (valor, índice)

    for (int i = 0; i < N; i++) {
        int x;
        cin >> x;

        while (!dq.empty() && dq.back().first <= x) {
            dq.pop_back();
        }

        dq.push_back({x, i});

        while (!dq.empty() && dq.front().second <= i - k) {
            dq.pop_front();
        }

        if (i >= k - 1) {
            cout << dq.front().first;

            if (i != N - 1) cout << ' ';
        }
    }

    cout << '\n';

    return true;
}

int main() {
    while (tratar_caso()) { }

    return 0;
}