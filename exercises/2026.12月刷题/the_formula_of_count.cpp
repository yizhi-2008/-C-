#include <iostream>
using namespace std;

int n;
int cnt=0;

long long memo[1001];


long long dfs(int n){
    if(memo[n]!=0)return memo[0];
    
}

int main(){
    cin>>n;
    memo[0]=1;
    memo[1]=1;

    for(int i=2;i<=n;i++){
        for(int j=0;j<=i/2;j++){
            memo[i]+=memo[j];
        }
    }
    cout<<memo[n];
}