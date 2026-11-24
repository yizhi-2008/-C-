#include <iostream>
using namespace std;

bool winner(int a, int b) {
    bool limakTurn = true;

    for (int i = 1; a >= 0 && b >= 0; ++i) {
        if (limakTurn) {
            a -= i;
            limakTurn = false;
        } else {
            b -= i;
            limakTurn = true;
        }
    }

    return a >= 0; // 也可以保留原来的 return a > b;
}

int main() {
    int T;
    cin >> T;

    for (int i = 0; i < T; ++i) {
        int Limak, Bob;
        cin >> Limak >> Bob;

        cout << (winner(Limak, Bob) ? "Limak" : "Bob") << '\n';
    }

    return 0;
}