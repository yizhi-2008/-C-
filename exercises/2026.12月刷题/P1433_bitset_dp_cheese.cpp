#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <algorithm>
using namespace std;

const double INF=1000000.0;


vector<vector<double>> dp(1<<16,vector<double>(16,INF));

int main(){
    int n;
    cin>>n;
    vector<pair<double,double>> pos(n);
    for(int i=0;i<n;i++){
        double x,y;
        cin>>x>>y;
        pos[i]={x,y};
    }
    //先把暴力版
    vector<vector<double>> dis(n,vector<double>(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            auto pos1=pos[i],pos2=pos[j];
            double x1=pos1.first,y1=pos1.second,x2=pos2.first,y2=pos2.second;
            double len=hypot(x1-x2,y1-y2);
            dis[i][j]=len;//嗯，记录从i->j的距离
        }
    }
    for(int i=0;i<n;i++){
        auto pos0=pos[i];
        double x0=pos0.first,y0=pos0.second;
        double len=hypot(x0,y0);
        dp[1<<i][i]=len;
    }

    //前一个数字是一个集合，后面的数字是什么呢,最后一位吃的是第几块(0->n-1);
    for(int mask=1;mask<(1<<16);mask++){//外循环把每一个集合都遍历了一遍
        for(int idx=0;idx<n;idx++){
            if((mask&(1<<idx))==0)continue;//集合里面没有这号，自然直接跳过
            for(int next=0;next<n;next++){//选择下一个奶酪
                if((mask>>next)&1)continue;//集合里面已经有了，自然不能要
                dp[mask|(1<<next)][next]=min(dp[mask|(1<<next)][next],dp[mask][idx]+dis[idx][next]);
            }
        }
    }
    double ans=100000000.0;
    int mask=0;
    for(int i=0;i<n;i++){
        mask+=pow(2,i);
    }
                                          for(int i=0;i<n;i++){
                                              ans=min(dp[mask][i],ans);
                                          }
                                          cout<<fixed<<setprecision(2)<<ans;
}