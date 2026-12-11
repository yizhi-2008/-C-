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

    vector<int> dp(m+1);//下标表示最大负重能装下的最大价值
    for(int i=0;i<s;i++){//选择一个组
        vector<int> ndp=dp;
        for(int j=0;j<=m;j++){
            for(auto x:group[i]){
                int A=x.first,B=x.second;
                if(j>=A&&dp[j-A]+B>ndp[j])ndp[j]=dp[j-A]+B;//dp最为基准不能动
            }
        }
        //处理完了一组
        dp.swap(ndp);//只交换指针，开销是常数
    }
    cout<<dp[m];
}