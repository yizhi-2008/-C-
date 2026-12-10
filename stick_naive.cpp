#include <cstdio>
#include <algorithm>
using namespace std;
const long long MOD = 1000000007LL;
const int MAXA = 100000;
long long cnt[MAXA + 1];

static inline long long C2(long long x) { return (x * (x - 1) / 2) % MOD; }

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int mx = 0;
    for (int i = 0; i < n; i++) { int a; scanf("%d", &a); cnt[a]++; mx = max(mx, a); }

    long long ans = 0;
    for (int x = 2; x <= mx; x++) {
        if (cnt[x] < 2) continue;
        long long base = C2(cnt[x]);           // ?????? 1 ??C(cnt[x],2)
        for (int a = 1; a * 2 <= x; a++) {
            int b = x - a;
            if (!cnt[a] || !cnt[b]) continue;
            long long pair;
            if (a == b) pair = C2(cnt[a]);     // ?????C(cnt[a],2)
            else        pair = (cnt[a] % MOD) * (cnt[b] % MOD) % MOD;
            ans = (ans + base * pair) % MOD;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
