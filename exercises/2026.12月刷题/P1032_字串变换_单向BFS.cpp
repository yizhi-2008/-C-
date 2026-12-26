#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string A, B;
    if (!(cin >> A >> B)) return 0;

    vector<pair<string, string>> rules;
    string a, b;
    while (cin >> a >> b) {
        rules.push_back({a, b});
    }

    if (A == B) {
        cout << 0 << '\n';
        return 0;
    }

    unordered_set<string> vis;
    vis.reserve(100000);
    queue<pair<string, int>> q;
    q.push({A, 0});
    vis.insert(A);

    while (!q.empty()) {
        auto [cur, d] = q.front();
        q.pop();
        if (d == 10) continue;

        for (const auto& rule : rules) {
            const string& from = rule.first;
            const string& to = rule.second;

            size_t pos = cur.find(from);
            while (pos != string::npos) {
                string nxt = cur;
                nxt.replace(pos, from.size(), to);

                if (nxt == B) {
                    cout << d + 1 << '\n';
                    return 0;
                }

                if (d + 1 < 10 && vis.insert(nxt).second) {
                    q.push({nxt, d + 1});
                }

                pos = cur.find(from, pos + 1);
            }
        }
    }

    cout << "NO ANSWER!\n";
    return 0;
}
