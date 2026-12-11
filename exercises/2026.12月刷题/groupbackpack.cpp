#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int n,m;
    cin>>m>>n;
    vector<int> a(n),b(n),c(n);

    for(int i=0;i<n;i++){
        cin>>a[i]>>b[i]>>c[i];
    }
    vector<int> C(c.begin(),c.end());
    sort(c.begin(),c.end());
    c.erase(unique(c.begin(),c.end()),c.end());
   // cout<<C[2];
    int s=(int)c.size();
    vector<vector<pair<int,int>>> group(c.size());
    for(int i=0;i<n;i++){
        int k=lower_bound(c.begin(),c.end(),C[i])-c.begin();
        group[k].push_back({a[i],b[i]});
    }

    vector<int> dp(m+1);
    for(int i=0;i<s;i++){//选一个分组
        for(int j=m;j>=0;j--){
            for(auto x:group[i]){
                int A=x.first,B=x.second;
                if(j>=A)dp[j]=max(dp[j],dp[j-A]+B);
            }
        }
        
    }
    cout<<dp[m];
}