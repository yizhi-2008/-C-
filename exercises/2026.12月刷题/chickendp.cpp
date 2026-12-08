#include <iostream>
#include <vector>
using namespace std;

vector<int> path(10);
vector<vector<int>> dp;
//每种1到3克，递归里面套循环
void dfs(int idx,int rest){
    if(idx==10)return;
    if(idx==9){
        if(rest>=1&&rest<=3){
            path[idx]=rest;
            dp.push_back(path);
            return;
        }else return;
    }

    for(int i=1;i<=3;i++){
        path[idx]=i;
        dfs(idx+1,rest-i);
    }
    
}


int main(){
    int n;
    cin>>n;
    dfs(0,n);
    cout<<dp.size()<<"\n";
    for(auto x:dp){
        for(auto y:x){
            cout<<y<<" ";
        }
        cout<<"\n";
    }
}