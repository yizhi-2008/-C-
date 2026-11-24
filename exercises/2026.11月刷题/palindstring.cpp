#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main(){
    string a;
    cin>>a;

    int n=(int)a.size();

    bool dp[n][n]={false};
    int Max=1;
    for(int len=1;len<=n;len++){
        for(int l=0;l<n-1;l++){
            int r=l+len-1;
            if(r>=n)break;
            if(l==r){
                dp[l][r]=true;
            }
            else if(r-l==1&&a[l]==a[r]){
                dp[l][r]=true;
                Max=max(Max,r-l+1);
            }
            else if(a[l]==a[r]&&dp[l+1][r-1]){
                dp[l][r]=true;
                Max=max(Max,r-l+1);
            }
        }
    }
    cout<<Max;
}