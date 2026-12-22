#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

// 63 个字符：A-Z, a-z, 0-9, 空格
int id(char c) {
    if ('A' <= c && c <= 'Z') return c - 'A';
    if ('a' <= c && c <= 'z') return 26 + (c - 'a');
    if ('0' <= c && c <= '9') return 52 + (c - '0');
    return 62; // 空格
}

char chr(int x) {
    if (x < 26) return char('A' + x);
    if (x < 52) return char('a' + (x - 26));
    if (x < 62) return char('0' + (x - 52));
    return ' ';
}

// 取出形如 #...# 中的内容
string inner(const string& line) {
    size_t l = line.find('#');
    size_t r = line.rfind('#');
    if (l == string::npos || r == string::npos || r <= l) return "";
    return line.substr(l + 1, r - l - 1);
}

long long gcdll(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    if (!getline(cin, line)) return 0;

    string s = inner(line);

    int n;
    cin >> n;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // nxt[i] = f(第 i 个字符)
    int nxt[63];
    for (int i = 0; i < 63; ++i) nxt[i] = i;

    for (int i = 0; i < n; ++i) {
        getline(cin, line);
        string p = inner(line);   // p = "xy"
        nxt[id(p[0])] = id(p[1]);
    }

    // 题目保证 f 是单射，所以每个字符都在一个循环里
    vector<vector<int>> cycle(63);
    for (int i = 0; i < 63; ++i) {
        int cur = i;
        do {
            cycle[i].push_back(cur);
            cur = nxt[cur];
        } while (cur != i);
    }

    // 所有循环长度的最小公倍数
    long long L = 1;
    for (int i = 0; i < 63; ++i) {
        long long len = (long long)cycle[i].size();
        L = L / gcdll(L, len) * len;
    }

    int m;
    cin >> m;

    while (m--) {
        // k 可能很大，用字符串读入，再对 L 取模
        string ks;
        cin >> ks;

        long long rem = 0;
        for (char c : ks) {
            rem = (rem * 10 + (c - '0')) % L;
        }

        // 当前查询下，每个字符最终变成谁
        int mp[63];
        for (int i = 0; i < 63; ++i) {
            int len = (int)cycle[i].size();
            mp[i] = cycle[i][(int)(rem % len)];
        }

        // 输出 #变换后的字符串#
        string out;
        out.reserve(s.size() + 2);
        out.push_back('#');
        for (char c : s) {
            out.push_back(chr(mp[id(c)]));
        }
        out.push_back('#');

        cout << out << '\n';
    }

    return 0;
}