// P1786 帮贡排序 —— 修正版
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

map<string, int> pri = {
    {"BangZhu", 1}, {"FuBangZhu", 2}, {"HuFa", 3},   {"ZhangLao", 4},
    {"TangZhu", 5}, {"JingYing", 6},  {"BangZhong", 7},
};

struct Member {
    string name;
    string job;
    long long con;   // 帮贡，最大 1e9，用 int 也够，求稳用 long long
    int rank;        // 等级
    int id;          // 输入顺序
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<Member> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i].name >> a[i].job >> a[i].con >> a[i].rank;
        a[i].id = i;
    }

    // 第一步：只把「非帮主、非副帮主」按帮贡重新排队
    // 帮贡相同按输入顺序。
    vector<int> rest;
    rest.reserve(n);
    for (int i = 0; i < n; ++i)
        if (a[i].job != "BangZhu" && a[i].job != "FuBangZhu")
            rest.push_back(i);

    sort(rest.begin(), rest.end(), [&](int x, int y) {
        if (a[x].con != a[y].con) return a[x].con > a[y].con;
        return a[x].id < a[y].id;
    });

    // 第二步：按名次发职位（名次只数非帮主/副帮主的人）
    for (int k = 0; k < (int)rest.size(); ++k) {
        int pos = k + 1;
        string nj;
        if (pos <= 2)       nj = "HuFa";       // 1~2   护法
        else if (pos <= 6)  nj = "ZhangLao";   // 3~6   长老
        else if (pos <= 13) nj = "TangZhu";    // 7~13  堂主
        else if (pos <= 38) nj = "JingYing";   // 14~38 精英
        else                nj = "BangZhong";  // 其余  帮众
        a[rest[k]].job = nj;
    }

    // 第三步：输出顺序 = 职位升序，等级降序，等级相同按输入顺序
    sort(a.begin(), a.end(), [](const Member& x, const Member& y) {
        if (pri[x.job] != pri[y.job]) return pri[x.job] < pri[y.job];
        if (x.rank != y.rank) return x.rank > y.rank;
        return x.id < y.id;
    });

    for (const auto& m : a)
        cout << m.name << ' ' << m.job << ' ' << m.rank << '\n';
    return 0;
}
