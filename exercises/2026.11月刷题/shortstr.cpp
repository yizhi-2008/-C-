#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
using namespace std;

int main(){
    string a;
    cin>>a;
    int curmax=1;
    int l=0;int r=0;

    int n=(int)a.size();
   // cout<<n<<"\n";
    vector<int> v(1000);
    while(r<n){
        //窗口平移
        while(v[a[r]-' ']==1){
            v[a[l]-' ']=0;
            l++;
        }
        v[a[r]-' ']=1;
        r++;
        curmax=max(curmax,r-l);
        //cout<<curmax<<"\n";
    }

    cout<<curmax;
}