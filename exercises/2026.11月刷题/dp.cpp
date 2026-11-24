// #include <iostream>
// #include <algorithm>
// #include <vector>
// #include <cmath>
// using namespace std;

// int getac(int a){
//     int n=0;
//     while(a>0){
//         n++;
//         a/=10;
//     }
//     return n;
// }

// int getsum(int a){
//     int n=0;
//     while(a>0){
//         n+=a%10;
//         a/=10;
//     }
//     return n;
// }

// int getmin(int a){
//     vector<int> v;
//     int n=getac(a);
//     int sum=getsum(a);

//     int first=a%10;
//     a/=10;
//     for(int i=0;i<n;i++){
//         v.push_back(abs(sum-first*2));
//         first=a%10;
//         a/=10;
//     }

//     auto it=min_element(v.begin(),v.end());
//     return *it;

// }


// int main(){
//     int n;
//     cin>>n;

//     int l,r;
//     for(int i=0;i<n;i++){
//         long long  sum=0;
//         cin>>l>>r;
//         for(int j=l;j<=r;j++){
//             sum+=getmin(j);
//         }
//         cout<<sum<<"\n";
//     }


// }
#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;

// dp[S][pos][p][b] : 总和固定为 S，当前在第 pos 位(0-based)，
// 前缀数位和 p，已经得到的最小差 b（10 表示 INF），
// 填完剩余 19-pos 位后，所有方案最终最小差之和。
static vector<ull> dp;
static int off[173];

static inline size_t idx(int S, int pos, int p, int b) {
    return (size_t)off[S] + (((size_t)pos * (S + 1) + p) * 11 + b);
}

void init() {
    int tot = 0;
    for (int S = 0; S <= 171; ++S) {
        off[S] = tot;
        tot += (S + 1) * 20 * 11;
    }
    off[172] = tot;
    dp.assign(tot, 0);

    for (int S = 0; S <= 171; ++S) {
        for (int p = 0; p <= S; ++p)
            for (int b = 0; b <= 10; ++b)
                dp[idx(S, 19, p, b)] = (p == S ? (ull)b : 0ULL);

        for (int pos = 18; pos >= 0; --pos) {
            int lim = min(S, 9 * pos);
            for (int p = 0; p <= lim; ++p) {
                for (int b = 0; b <= 10; ++b) {
                    ull res = 0;
                    for (int d = 0; d <= 9 && p + d <= S; ++d) {
                        int np = p + d;
                        int nb = b;
                        if (pos <= 17) {              // 在第 pos 位后切分：k = pos+1 <= 18
                            int cand = abs(2 * np - S);
                            if (cand < nb) nb = cand;
                        }
                        res += dp[idx(S, pos + 1, np, nb)];
                    }
                    dp[idx(S, pos, p, b)] = res;
                }
            }
        }
    }
}

// 返回 sum_{0 <= x <= N} fake_g(x)，其中 x 补成 19 位；
// 0..9 的 fake_g 恰好等于 x，10 以上等于真正的 g(x)。
ull prefixPadded(ull N) {
    int d[19];
    for (int i = 18; i >= 0; --i) { d[i] = (int)(N % 10); N /= 10; }

    int best[172];
    fill(best, best + 172, 10);
    int pref = 0;
    ull ans = 0;

    for (int i = 0; i < 19; ++i) {
        for (int c = 0; c < d[i]; ++c) {
            int np = pref + c;
            if (i <= 17) {
                for (int S = np; S <= 171; ++S) {
                    int cand = abs(2 * np - S);
                    int nb = min(cand, best[S]);
                    ans += dp[idx(S, i + 1, np, nb)];
                }
            } else {
                // 最后一位不是合法切分点，总和只能等于 np
                ans += best[np];
            }
        }

        pref += d[i];
        if (i <= 17) {
            for (int S = 0; S <= 171; ++S) {
                int cand = abs(2 * pref - S);
                if (cand < best[S]) best[S] = cand;
            }
        }
    }
    ans += best[pref];                  // N 本身
    return ans;
}

ull prefix(ull N) {
    if (N < 10) return 0;
    return prefixPadded(N) - 45ULL;     // 减去 1+2+...+9
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        ull l, r;
        cin >> l >> r;
        cout << prefix(r) - prefix(l - 1) << '\n';
    }
    return 0;
}