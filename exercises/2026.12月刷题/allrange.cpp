#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

int n;
vector<int> path;
vector<int> used(10);

void dfs(int res){
    if(res==0){
        for(int x:path){
            cout<<setw(5)<<x;
        }
        cout<<"\n";
    }
    for(int i=1;i<=n;i++){
        if(used[i])continue;
        used[i]=1;
        path.push_back(i);
        dfs(res-1);
        used[i]=0;
        path.pop_back();
    }
}

int main(){
    cin>>n;
    dfs(n);
}