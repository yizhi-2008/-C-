// 2^P - 1 : digit count + last 500 digits, 1000 < P < 3100000
#include <cstdio>
#include <cmath>
#include <vector>
#include <string>
#include <cstring>
using namespace std;

static const int MODD = 500;   // keep 500 decimal digits
static const int BASE = 10000; // base 10^4 limbs
static const int W = 4;
static const int LIMBS = (MODD + W - 1) / W; // 125 limbs

static void mulmod(unsigned int *a, const unsigned int *b) {
    static unsigned long long tmp[LIMBS];
    for (int i = 0; i < LIMBS; i++) tmp[i] = 0;
    for (int i = 0; i < LIMBS; i++) {
        unsigned long long ai = a[i];
        if (!ai) continue;
        unsigned long long carry = 0;
        for (int j = 0; i + j < LIMBS; j++) {
            unsigned long long cur = tmp[i + j] + ai * b[j] + carry;
            tmp[i + j] = cur % BASE;
            carry = cur / BASE;
        }
    }
    for (int i = 0; i < LIMBS; i++) a[i] = (unsigned int)tmp[i];
}

int main() {
    int P;
    if (scanf("%d", &P) != 1) return 0;

    static unsigned int res[LIMBS], base[LIMBS];
    memset(res, 0, sizeof(res));
    memset(base, 0, sizeof(base));
    res[0] = 1;
    base[0] = 2;
    int e = P;
    while (e) {
        if (e & 1) mulmod(res, base);
        mulmod(base, base);
        e >>= 1;
    }
    int i = 0;
    while (res[i] == 0) { res[i] = BASE - 1; i++; }
    res[i]--;

    double lg = (double)P * 0.30102999566398119521373889472449;
    long long digits = (long long)lg + 1;
    printf("%lld\n", digits);

    char s[MODD + 1];
    for (int k = LIMBS - 1; k >= 0; k--) {
        int off = (LIMBS - 1 - k) * W;
        unsigned int x = res[k];
        s[off + 0] = (char)('0' + x / 1000 % 10);
        s[off + 1] = (char)('0' + x / 100 % 10);
        s[off + 2] = (char)('0' + x / 10 % 10);
        s[off + 3] = (char)('0' + x % 10);
    }
    s[MODD] = 0;
    for (int k = 0; k < 10; k++) {
        printf("%.50s\n", s + k * 50);
    }
    return 0;
}
