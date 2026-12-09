#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

vector<int> path(23);
vector<vector<int>> dp;

void dfs(int n,int res,int k,int idx){//
    if(res==0){
        dp.push_back(path);
        return;
    }
    for(int i=k;i<=n;i++){
            path[idx]=i;
 dfs(n,res-1,i+1,idx+1);
    }
}

int main(){
    int n,r;
    cin>>n>>r;

    dfs(n,r,1,0);
    for(auto x:dp){
        for(int i=0;i<r;i++){
            cout<<setw(3)<<x[i];
        }
        cout<<"\n";
    }
    //cout<<dp.size();
}