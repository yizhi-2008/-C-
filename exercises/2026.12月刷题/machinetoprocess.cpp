// 洛谷 P1065 作业调度方案
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int m, n;                       // m 台机器，n 个工件（每个工件 m 道工序）
    if(!(cin >> m >> n)) return 0;

    int cnt = m * n;
    vector<int> order(cnt);
    for(int i = 0; i < cnt; ++i){
        cin >> order[i];
        --order[i];                 // 工件号 1..n -> 0..n-1
    }

    vector<vector<int>> machine(n, vector<int>(m));
    vector<vector<int>> cost(n, vector<int>(m));
    for(int i = 0; i < n; ++i)
        for(int j = 0; j < m; ++j){
            cin >> machine[i][j];
            --machine[i][j];        // 机器号 1..m -> 0..m-1
        }
    for(int i = 0; i < n; ++i)
        for(int j = 0; j < m; ++j)
            cin >> cost[i][j];

    long long total = 0;
    for(int i = 0; i < n; ++i)
        for(int j = 0; j < m; ++j)
            total += cost[i][j];

    vector<vector<char>> busy(m, vector<char>(total + 2, 0));

    vector<int> step(n, 0);         // 工件 i 已经安排了几个工序
    vector<int> finish(n, 0);       // 工件 i 上一道工序的结束时刻
    int ans = 0;

    for(int i = 0; i < cnt; ++i){
        int o = order[i];
        int s = step[o];
        int w = machine[o][s];
        int t = cost[o][s];

        int st = finish[o];         // 最早开始时刻
        while(true){
            bool ok = true;
            for(int j = st + 1; j <= st + t; ++j){
                if(busy[w][j]){ ok = false; st = j; break; }
            }
            if(ok) break;
        }

        finish[o] = st + t;
        for(int k = st + 1; k <= st + t; ++k)
            busy[w][k] = 1;
        ++step[o];
        ans = max(ans, finish[o]);
    }

    cout << ans << '\n';
    return 0;
}