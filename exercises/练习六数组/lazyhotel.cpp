#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long d;
    cin >> n >> d;

    vector<long long> x(n);
    for (int i = 0; i < n; i++) {
        cin >> x[i];
    }

    long long ans = 2; // 最左边旅馆左侧、最右边旅馆右侧

    for (int i = 0; i + 1 < n; i++) {
        long long gap = x[i + 1] - x[i];

        if (gap == 2 * d) {
            ans += 1;
        } else if (gap > 2 * d) {
            ans += 2;
        }
    }

    cout << ans << '\n';

    return 0;
}