// 版本 1260bfb：multiset 等待队列 + 暴力遍历青蛙
// 在算法部分加入 clock() 计时（输入全部读入后再开始计时，输出不计时）
#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <ctime>
using namespace std;

struct frog
{
    int id;
    int length;
    int pos;
    int SUM = 0;

    bool operator<(const frog &b)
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

    multiset<pair<int, int>> waiting;

    for (int i = 0; i < m; i++)
    {
        int x = queries[i].first, mm = queries[i].second;
        bool ate = false;
        for (int j = 0; j < n; j++)
        {
            if (Frog[j].pos <= x && x - Frog[j].pos <= Frog[j].length)
            {
                Frog[j].length += mm;
                Frog[j].SUM++;
                ate = true;
                bool continuation = true;
                bool ate1 = false;

                while (continuation)
                {
                    auto it = waiting.begin();
                    ate1 = false;
                    if (it == waiting.end())
                        break;
                    while (it != waiting.end())
                    {
                        if (it->first >= Frog[j].pos && Frog[j].length + Frog[j].pos >= it->first)
                        {
                            Frog[j].length += it->second;
                            Frog[j].SUM++;
                            waiting.erase(it);
                            ate1 = true;
                        }
                        if (ate1)
                        {
                            continuation = true;
                            break;
                        }
                        if (!ate1)
                        {
                            continuation = false;
                        }
                        it++;
                    }
                }
                break;
            }
        }
        if (!ate)
            waiting.emplace(x, mm);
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

    fprintf(stderr, "multiset time = %.3f ms\n", 1000.0 * (t1 - t0) / CLOCKS_PER_SEC);
}
