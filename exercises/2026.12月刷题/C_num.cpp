#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 998244353;
static constexpr int MAXN = 10000007;

int lp[MAXN];
int f[MAXN], s2v[MAXN], gv[MAXN], deltav[MAXN], epsv[MAXN];
int primes[700005];

// op=0：B=p^k 时，所有 A 的贡献
inline int loc_f(int p, int k) {
    long long ret = 0, pp = 1, sig = 1, sig2k = 0, sp = 0;
    for (int t = 0; t <= 2 * k; ++t) {
        if (t >= k) ret += sig;
        if (t >= 1 && t <= k) sp += pp;
        if (t == 2 * k) sig2k = sig;
        pp = pp * p % MOD;
        sig = (sig * p + 1) % MOD;
        if (ret >= (1LL << 62)) ret %= MOD;
    }
    ret %= MOD;
    sp %= MOD;
    return (int)((ret + sig2k * sp) % MOD);
}

// 条件①、②：S(p^{2k})
inline int loc_sigma2(int p, int k) {
    long long sig = 1;
    for (int t = 1; t <= 2 * k; ++t) sig = (sig * p + 1) % MOD;
    return (int)sig;
}

// 条件③：(2k+1)p^k
inline int loc_gamma(int p, int k) {
    long long pk = 1;
    for (int t = 1; t <= k; ++t) pk = pk * p % MOD;
    return (int)(pk * (2 * k + 1) % MOD);
}

// 条件④：sum_{e=0}^{floor(3k/2)} p^{3k-2e}
inline int loc_delta(int p, int k) {
    long long p2 = 1LL * p * p % MOD;
    long long ret = 0;
    long long pp = ((3 * k) & 1) ? p : 1;
    for (int t = (3 * k) & 1; t <= 3 * k; t += 2) {
        ret += pp;
        if (ret >= MOD) ret -= MOD;
        pp = pp * p2 % MOD;
    }
    return (int)ret;
}

// 条件⑤、⑥：sum_{t=ceil(k/2)}^{floor(3k/2)} p^t
inline int loc_eps(int p, int k) {
    int lo = (k + 1) / 2;
    int hi = 3 * k / 2;
    long long pp = 1, ret = 0;
    for (int t = 1; t <= lo; ++t) pp = pp * p % MOD;
    for (int t = lo; t <= hi; ++t) {
        ret += pp;
        if (ret >= MOD) ret -= MOD;
        pp = pp * p % MOD;
    }
    return (int)ret;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int op, n;
    cin >> op >> n;

    // 线性筛：lp[i] = i 的最小质因数
    int cnt = 0;
    for (int i = 2; i <= n; ++i) {
        if (!lp[i]) {
            lp[i] = i;
            primes[cnt++] = i;
        }
        for (int j = 0; j < cnt && 1LL * i * primes[j] <= n; ++j) {
            int v = i * primes[j];
            lp[v] = primes[j];
            if (i % primes[j] == 0) break;
        }
    }

    f[1] = 1;
    long long sumF = 1;
    long long sumS2 = 1, sumG = 1, sumDelta = 1, sumEps = 1;

    if (op == 1) {
        s2v[1] = gv[1] = deltav[1] = epsv[1] = 1;
    }

    for (int i = 2; i <= n; ++i) {
        int p = lp[i];
        int q = p;
        int m = i / p;
        int a = 1;

        // 把 i 拆成 p^a * m，且 p 不整除 m
        while (m % p == 0) {
            q *= p;
            m /= p;
            ++a;
        }

        if (m == 1) {
            // i 本身是素数幂
            f[i] = loc_f(p, a);
            if (op == 1) {
                s2v[i] = loc_sigma2(p, a);
                gv[i] = loc_gamma(p, a);
                deltav[i] = loc_delta(p, a);
                epsv[i] = loc_eps(p, a);
            }
        } else {
            // 积性函数：f(i) = f(p^a) * f(m)
            f[i] = (int)(1LL * f[q] * f[m] % MOD);
            if (op == 1) {
                s2v[i] = (int)(1LL * s2v[q] * s2v[m] % MOD);
                gv[i] = (int)(1LL * gv[q] * gv[m] % MOD);
                deltav[i] = (int)(1LL * deltav[q] * deltav[m] % MOD);
                epsv[i] = (int)(1LL * epsv[q] * epsv[m] % MOD);
            }
        }

        sumF += f[i];
        if (sumF >= MOD) sumF -= MOD;

        if (op == 1) {
            sumS2 += s2v[i];
            if (sumS2 >= MOD) sumS2 -= MOD;

            sumG += gv[i];
            if (sumG >= MOD) sumG -= MOD;

            sumDelta += deltav[i];
            if (sumDelta >= MOD) sumDelta -= MOD;

            sumEps += epsv[i];
            if (sumEps >= MOD) sumEps -= MOD;
        }
    }

    if (op == 0) {
        cout << sumF % MOD << '\n';
        return 0;
    }

    long long W1 = 1LL * n * (n + 1) / 2 % MOD;
    long long ans =
        (sumF - 2 * sumS2 % MOD - sumG - sumDelta
         - 2 * sumEps % MOD + 5 * W1) % MOD;

    if (ans < 0) ans += MOD;

    cout << ans << '\n';
    return 0;
}