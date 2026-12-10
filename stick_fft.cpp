#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;
const long long MOD = 1000000007LL;

struct Cpx {
    double r, i;
    Cpx(double r_ = 0, double i_ = 0) : r(r_), i(i_) {}
    Cpx operator+(const Cpx &o) const { return Cpx(r + o.r, i + o.i); }
    Cpx operator-(const Cpx &o) const { return Cpx(r - o.r, i - o.i); }
    Cpx operator*(const Cpx &o) const { return Cpx(r * o.r - i * o.i, r * o.i + i * o.r); }
};

void fft(vector<Cpx> &a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * M_PI / len * (inv ? 1 : -1);
        Cpx wl(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            Cpx w(1, 0);
            for (int j = 0; j < len / 2; j++) {
                Cpx u = a[i + j], v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w = w * wl;
            }
        }
    }
    if (inv) for (auto &x : a) { x.r /= n; x.i /= n; }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    const int MAXA = 100000;
    static int cnt[MAXA + 1];
    int mx = 0;
    for (int i = 0; i < n; i++) { int a; scanf("%d", &a); cnt[a]++; if (a > mx) mx = a; }

    int N = 1;
    while (N < 2 * mx + 1) N <<= 1;
    vector<Cpx> f(N);
    for (int i = 0; i <= mx; i++) f[i] = Cpx((double)cnt[i], 0);
    fft(f, false);
    for (auto &x : f) x = x * x;
    fft(f, true);

    long long ans = 0;
    for (int x = 2; x <= mx; x++) {
        if (cnt[x] < 2) continue;
        long long S = (long long)llround(f[x].r);          // sum_{a+b=x} cnt[a]cnt[b]
        long long T = 0, U = 0;                             // ??? a==b ???
        if (x % 2 == 0) {
            long long c = cnt[x / 2];
            T = c * c;
            U = c * (c - 1) / 2;
        }
        long long pairs = (S - T) / 2 + U;                  // ?????
        long long base = (1LL * cnt[x] * (cnt[x] - 1) / 2) % MOD;
        ans = (ans + base * (pairs % MOD)) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
