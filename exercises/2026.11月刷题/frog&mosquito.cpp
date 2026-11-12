    #include <iostream>
    #include <vector>
    #include <set>
    #include <algorithm>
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
        int n, m;
        cin >> n >> m;
        vector<frog> Frog(n);

        for (int i = 0; i < n; i++)
        {
            cin >> Frog[i].pos >> Frog[i].length;
            Frog[i].id = i;
        }

        sort(Frog.begin(), Frog.end());

        int x, mm;
        multiset<pair<int, int>> waiting;

        for (int i = 0; i < m; i++)
        {
            cin >> x >> mm;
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
                            if (ate1){
                                continuation = true;
                                break;
                            }
                            if(!ate1){
                                continuation=false;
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

        vector<frog> helper(n);
        for (int i = 0; i < n; i++)
        {
            helper[Frog[i].id] = Frog[i];
        }

        for (int i = 0; i < n; i++)
        {
            cout << helper[i].SUM << " " << helper[i].length << "\n";
        }
    }