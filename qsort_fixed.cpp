#include <iostream>
#include <algorithm>
#include <vector>
#include <random>
using namespace std;

void quicksort(vector<int>& v, int l, int r) {
    if (l >= r) return;
    int i = l, j = r;
    int pivot = v[l + (r - l) / 2];
    while (i <= j) {
        while (i <= r && v[i] < pivot) i++;
        while (j >= l && v[j] > pivot) j--;
        if (i <= j) {
            swap(v[i], v[j]);
            i++; j--;
        }
    }
    quicksort(v, l, j);
    quicksort(v, i, r);
}

void quicksort_buggy(vector<int>& v, int l, int r) {
    if (l >= r) return;
    int mid = l + (r - l) / 2;
    int i = l;
    int j = r;
    int pivot = v[mid];
    while (l < r) {
        while (v[i] < pivot && i < j) i++;
        while (v[j] > pivot && j > i) j--;
        if (l < r) {
            swap(v[i], v[j]);
            i++;
            j--;
        }
    }
    quicksort_buggy(v, 0, j);
    quicksort_buggy(v, i, r);
}

int main() {
    vector<vector<int>> cases = {
        {}, {1}, {2, 1}, {1, 2}, {3, 1, 2}, {5, 3, 8, 1, 9, 2, 7},
        {4, 4, 4, 4}, {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1},
        {2, 1, 2, 1, 2, 1}, {0, -1, -5, 3, 100, -100}
    };
    bool ok = true;
    for (auto& c : cases) {
        auto a = c, b = c;
        quicksort(a, 0, (int)a.size() - 1);
        sort(b.begin(), b.end());
        if (a != b) {
            ok = false;
            cout << "FAIL:";
            for (int x : c) cout << ' ' << x;
            cout << '\n';
        }
    }
    cout << (ok ? "basic cases: PASS" : "basic cases: FAIL") << '\n';

    mt19937 rng(12345);
    for (int t = 0; t < 5000; ++t) {
        int n = (int)(rng() % 200);
        vector<int> a(n), b;
        for (auto& x : a) x = (int)(rng() % 41) - 20;
        b = a;
        quicksort(a, 0, n - 1);
        sort(b.begin(), b.end());
        if (a != b) { cout << "random round " << t << " FAIL\n"; return 1; }
    }
    cout << "random 5000 rounds (dup-heavy): PASS\n";

    // 大数组，验证没有退化爆栈
    vector<int> big(200000);
    for (auto& x : big) x = (int)(rng() % 1000);
    auto ref = big;
    quicksort(big, 0, (int)big.size() - 1);
    sort(ref.begin(), ref.end());
    cout << "n=200000: " << (big == ref ? "PASS" : "FAIL") << '\n';
    return 0;
}
