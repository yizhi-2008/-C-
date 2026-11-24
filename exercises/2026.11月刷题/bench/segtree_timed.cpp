// 版本 60dbc44：线段树维护区间最大值 + findfirst(lower_bound)
// 在算法部分加入 clock() 计时（输入全部读入后再开始计时，输出不计时）
#include <iostream>
#include <algorithm>
#include <vector>
#include <set> // multiset不存在
#include <ctime>
using namespace std;

struct Segtree
{
    int n;
    vector<long long> remx;
    Segtree(int n) { build(n); }

    void build(int n1)
    {
        n = n1;
        remx.assign(4 * n + 4, -1e18);
    }

    void update(int index, int value, int node, int l, int r)
    {
        if (l == r)
        {
            remx[node] = value;
            return;
        }
        int mid = l + (r - l) / 2;
        if (index <= mid)
        {
            update(index, value, node * 2, l, mid);
        }
        else
        {
            update(index, value, node * 2 + 1, mid + 1, r);
        }
        remx[node] = max(remx[node * 2], remx[node * 2 + 1]);
    }

    void update(int index, int value)
    {
        update(index, value, 1, 0, n - 1);
    }

    int findfirst(int target, int rb, int node, int l, int r)
    {
        if (l > rb || remx[node] < target)
            return -1;
        if (l == r)
            return l;
        int mid = l + (r - l) / 2;
        int result = findfirst(target, rb, node * 2, l, mid);
        if (result != -1)
            return result;
        return findfirst(target, rb, node * 2 + 1, mid + 1, r);
    }

    int findfirst(int target, int rb)
    {
        return findfirst(target, rb, 1, 0, n - 1);
    }
};

struct frog
{
    int id;
    int SUM = 0;
    int pos;
    int length;

    bool operator<(const frog &b) const
    {
        return pos < b.pos;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<frog> Frog(n);
    for (int i = 0; i < n; i++)
    {
        cin >> Frog[i].pos >> Frog[i].length;
        Frog[i].id = i;
    }

    // 先把所有询问读进来，保证计时只覆盖算法本身
    vector<pair<int, int>> queries(m);
    for (int i = 0; i < m; i++)
        cin >> queries[i].first >> queries[i].second;

    clock_t t0 = clock();

    sort(Frog.begin(), Frog.end());

    vector<int> frogpos(n);
    vector<int> frogid(n);
    vector<int> froglength(n);
    for (int i = 0; i < n; i++)
    {
        frogpos[i] = Frog[i].pos;
        frogid[i] = Frog[i].id;
        froglength[i] = Frog[i].length;
    }

    Segtree seg(n);
    for (int i = 0; i < n; i++)
    {
        seg.update(i, frogpos[i] + froglength[i]);
    }

    multiset<pair<int, int>> waiting;

    for (int i = 0; i < m; i++)
    {
        int x = queries[i].first, mm = queries[i].second;
        int rb = int(upper_bound(frogpos.begin(), frogpos.end(), x) - frogpos.begin() - 1);
        int j = seg.findfirst(x, rb);
        if (j == -1)
        {
            waiting.emplace(x, mm);
            continue;
        }

        Frog[j].length += mm;
        Frog[j].SUM++;
        int reach = Frog[j].length + Frog[j].pos;
        auto it = waiting.lower_bound({Frog[j].pos, -1e9});
        while (it != waiting.end() && it->first <= reach)
        {
            reach += it->second;
            Frog[j].SUM++;
            Frog[j].length += it->second;
            it = waiting.erase(it);
        }

        seg.update(j, reach);
    }

    clock_t t1 = clock();

    vector<frog> helper(n);
    for (int i = 0; i < n; i++)
    {
        helper[Frog[i].id] = Frog[i];
    }
    for (int i = 0; i < n; i++)
    {
        cout << helper[i].SUM << " " << helper[i].length << "\n";
    }

    fprintf(stderr, "segtree  time = %.3f ms\n", 1000.0 * (t1 - t0) / CLOCKS_PER_SEC);
}
