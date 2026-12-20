#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

int n,m,x,y;

int dx[]={2,2,1,1,-1,-1,-2,-2};
int dy[]={-1,1,-2,2,-2,2,-1,1};

int dp[401][401];

int main(){
    cin>>n>>m>>x>>y;
    fill(&dp[0][0],&dp[0][0]+401*401,-1);
    queue<pair<int,int>> q;
    
    for(int i=0;i<8;i++){
        int nx=x+dx[i],ny=y+dy[i];
        if(nx<1||nx>n||ny<1||ny>m)continue;
        dp[nx][ny]=1;
        q.push({nx,ny});
    }
    while(!q.empty()){
        auto tmp=q.front();
        q.pop();
        int a=tmp.first,b=tmp.second;
         for(int i=0;i<8;i++){
            int nx=a+dx[i],ny=b+dy[i];
            if(nx<1||nx>n||ny<1||ny>m)continue;
            if(dp[nx][ny]!=-1)continue;//证明已经初始化了
            dp[nx][ny]=1+dp[a][b];
            q.push({nx,ny});
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            if(i==x&&j==y)cout<<0<<" ";
            else cout<<dp[i][j]<<" ";
        }
        cout<<"\n";
    }
}