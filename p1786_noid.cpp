#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <map>
using namespace std;

map<string,int> mp={{"BangZhu",1},{"FuBangZhu",2},{"HuFa",3},{"ZhangLao",4},{"TangZhu",5},{"JingYing",6},{"BangZhong",7}};

struct bang { string name, job; int con, rank; };

int main(){
    int n; cin >> n;
    vector<bang> v(n);
    for (int i = 0; i < n; ++i) cin >> v[i].name >> v[i].job >> v[i].con >> v[i].rank;

    for (int i = 0; i < n; ++i) {
        if (mp[v[i].job] <= 2) continue;
        int r = 1;
        for (int j = 0; j < n; ++j) {
            if (mp[v[j].job] <= 2) continue;
            if (v[j].con > v[i].con || (v[j].con == v[i].con && j < i)) ++r;
        }
        if (r <= 2) v[i].job = "HuFa";
        else if (r <= 6) v[i].job = "ZhangLao";
        else if (r <= 13) v[i].job = "TangZhu";
        else if (r <= 38) v[i].job = "JingYing";
        else v[i].job = "BangZhong";
    }

    stable_sort(v.begin(), v.end(), [](const bang& a, const bang& b){ return a.rank > b.rank; });
    stable_sort(v.begin(), v.end(), [](const bang& a, const bang& b){ return mp[a.job] < mp[b.job]; });

    for (auto& x : v) cout << x.name << ' ' << x.job << ' ' << x.rank << '\n';
}
