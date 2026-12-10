#include <iostream>
#include <vector>
using namespace std;

void quicksort_buggy(vector<int>& v, int l, int r) {
    if (l >= r) return;
    int mid = l + (r - l) / 2;
    int i = l, j = r;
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
    vector<int> a = {5, 3, 8, 1, 9, 2, 7};
    cerr << "start" << endl;
    quicksort_buggy(a, 0, (int)a.size() - 1);
    cerr << "done" << endl;
    return 0;
}
