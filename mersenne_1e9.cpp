#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

class superint {
public:
    static const int BASE  = 1000000000;
    static const int LIMBS = 56;
    vector<int> v;
    superint() {}
    explicit superint(int x) { v.push_back(x); }
    explicit superint(const string& s) {
        for (int i = (int)s.size(); i > 0; i -= 9) {
            int b = i >= 9 ? i - 9 : 0;
            v.push_back(atoi(s.substr(b, i - b).c_str()));
        }
        trim();
    }
    void trim() { if (v.empty()) v.push_back(0); while (v.size() > 1 && v.back() == 0) v.pop_back(); }
    string str() const {
        string r = to_string(v.back());
        char buf[16];
        for (int i = (int)v.size() - 2; i >= 0; i--) { snprintf(buf, sizeof buf, "%09d", v[i]); r += buf; }
        return r;
    }
    static void mulmod(vector<int>& a, const vector<int>& b) {
        static unsigned long long tmp[LIMBS];
        for (int i = 0; i < LIMBS; i++) tmp[i] = 0;
        int nb = (int)b.size() < LIMBS ? (int)b.size() : LIMBS;
        for (int i = 0; i < (int)a.size() && i < LIMBS; i++) {
            if (!a[i]) continue;
            unsigned long long ai = (unsigned long long)a[i], carry = 0;
            int j = 0;
            for (; j < nb && i + j < LIMBS; j++) {
                unsigned long long cur = tmp[i + j] + ai * (unsigned long long)b[j] + carry;
                tmp[i + j] = cur % BASE;
                carry      = cur / BASE;
            }
            for (int k = i + j; carry && k < LIMBS; k++) {   // flush the last carry
                unsigned long long cur = tmp[k] + carry;
                tmp[k] = cur % BASE;
                carry  = cur / BASE;
            }
        }
        a.assign(LIMBS, 0);
        for (int i = 0; i < LIMBS; i++) a[i] = (int)tmp[i];
        while (a.size() > 1 && a.back() == 0) a.pop_back();
    }
    superint pow(int e) const {
        superint res(1), b(*this);
        while (e) { if (e & 1) mulmod(res.v, b.v); mulmod(b.v, b.v); e >>= 1; }
        return res;
    }
};

int main() {
    int P;
    if (scanf("%d", &P) != 1) return 0;
    superint r = superint(2).pow(P);
    r.v[0] -= 1;
    long long digits = (long long)((double)P * 0.30102999566398119521373889472449) + 1;
    printf("%lld\n", digits);
    string s = r.str();
    if ((int)s.size() < 500) s = string(500 - s.size(), '0') + s;
    else s = s.substr(s.size() - 500);
    for (int i = 0; i < 10; i++) printf("%s\n", s.substr(i * 50, 50).c_str());
}

