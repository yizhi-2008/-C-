#include <bits/stdc++.h>
using namespace std;

vector<pair<string, string>> forwardRules, backwardRules;

// 从 src 出发，只用到 5 层，记录每个状态的最少步数
void bfs(const string& src, const vector<pair<string, string>>& rules,
         unordered_map<string, int>& dist) {
    queue<string> q;
    dist.reserve(20000);
    dist[src] = 0;
    q.push(src);

    while (!q.empty()) {
        string cur = q.front();
        q.pop();
        int d = dist[cur];
        if (d == 5) continue;

        for (const auto& rule : rules) {
            const string& from = rule.first;
            const string& to = rule.second;

            size_t pos = cur.find(from);
            while (pos != string::npos) {
                string nxt = cur;
                nxt.replace(pos, from.size(), to);
                if (dist.find(nxt) == dist.end()) {
                    dist.emplace(nxt, d + 1);
                    q.push(nxt);
                }
                pos = cur.find(from, pos + 1);  // 在“原串”上找下一个匹配位置
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string A, B;
    if (!(cin >> A >> B)) return 0;

    string x, y;
    while (cin >> x >> y) {
        forwardRules.push_back({x, y});
        backwardRules.push_back({y, x});  // 反向规则
    }

    if (A == B) {
        cout << 0 << '\n';
        return 0;
    }

    unordered_map<string, int> distA, distB;
    bfs(A, forwardRules, distA);
    bfs(B, backwardRules, distB);

    int ans = INT_MAX;
    for (const auto& [s, da] : distA) {
        auto it = distB.find(s);
        if (it != distB.end()) ans = min(ans, da + it->second);
    }

    if (ans == INT_MAX) cout << "NO ANSWER!\n";
    else cout << ans << '\n';

    return 0;
}
