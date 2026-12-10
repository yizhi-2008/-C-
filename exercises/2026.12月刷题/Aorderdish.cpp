#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int n,m;
    cin>>n>>m;
    vector<int> dish(n+1);
    for(int i=1;i<=n;i++){
        cin>>dish[i];
    }

    vector<int> dp(m+1);//表示下标i元刚好可以花光的方案数
    dp[0]=1;
    for(int i=1;i<=n;i++){//外循环开始选菜
        for(int j=m;j>=dish[i];j--){
            dp[j]+=dp[j-dish[i]];
        }
    }
    cout<<dp[m];
}