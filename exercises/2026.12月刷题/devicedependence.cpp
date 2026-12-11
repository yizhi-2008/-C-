#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int n,m;
    cin>>n>>m;
    vector<int> v(m),w(m),q(m),sat(m);
    vector<int> Q;
    Q.push_back(0);
    for(int i=0;i<m;i++){
        cin>>v[i]>>w[i]>>q[i];
        sat[i]=v[i]*w[i];
        if(q[i]==0)Q.push_back(i+1);
    }

    // vector<int> Q=q;//拷贝一份，开始离散化和分组
    // sort(Q.begin(),Q.end());
    // Q.erase(unique(Q.begin(),Q.end()),Q.end());//Q[i]得到是主件元素
    int s=Q.size();
    vector<vector<pair<int,int>>> group(s);//创建

    for(int i=0;i<m;i++){
        int k=lower_bound(Q.begin(),Q.end(),q[i])-Q.begin();
        group[k].push_back({v[i],sat[i]});
    }
//cout<<v[Q[1]-1]<<"\n";
    vector<vector<pair<int,int>>> device(s);//先是价格，后是乘积
    for(int i=1;i<s;i++){
        int a1=v[Q[i]-1];
        int b1=a1*w[Q[i]-1];
     //   cout<<b1<<"\n";
        device[i].push_back({a1,b1});
        if(group[i].empty())continue;//下一个组；
        else if(group[i].size()==1)device[i].push_back({v[Q[i]-1]+group[i][0].first,b1+group[i][0].second});
        else{
            device[i].push_back({v[Q[i]-1]+group[i][0].first,b1+group[i][0].second});
            device[i].push_back({v[Q[i]-1]+group[i][1].first,b1+group[i][1].second});
            device[i].push_back({v[Q[i]-1]+group[i][0].first+group[i][1].first,b1+group[i][0].second+group[i][1].second});
        }
    }
    //这里有一个组很特殊，也就是group[0],这是所有主件所在，买了主件才能买后续

    //分组完了
    vector<int> dp(n+1);
    for(int i=0;i<s;i++){//选一个组
        for(int j=n;j>=0;j--){
            for(auto x:device[i]){
                if(j>=x.first){
                int v1=x.first,sat1=x.second;
                dp[j]=max(dp[j],dp[j-v1]+sat1);
                }
            }
        }
    }
        cout<<dp[n];
}