#include <iostream>
#include <vector>
using namespace std;

int findmax(vector<int> & v){
    int i=1;
    for(int j=2;j<(int)v.size();j++){
        if(v[j]>v[i])i=j;//记住是要和当前最大值比较
    }
    return i;
}

int main(){
    int n,m;
    cin>>n>>m;
    vector<int> city(n+1);
    vector<int> candidate(n+1);

    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            cin>>city[j];
        }
        candidate[findmax(city)]++;
    }


    int winner=findmax(candidate);
    cout<<winner;
}