#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n,m,t;

//int memo[6][6];

int sx,sy,ex,ey;
vector<vector<int>> used(6,vector<int>(6));
vector<pair<int,int>> bar;
int cnt=0;

int dx[4]={1,-1,0,0};
int dy[4]={0,0,-1,1};

void dfs(int x,int y){
    if(x==ex&&y==ey){
        cnt++;
        return;
    }
    for(int i=0;i<4;i++){
        int nx=x+dx[i],ny=y+dy[i];//这是变化后的坐标
        auto p=find(bar.begin(),bar.end(),pair{nx,ny});
        if(nx>=0&&nx<n&&ny>=0&&ny<m&&p==bar.end()){
            if(used[x][y])continue;
            used[x][y]=1;
            dfs(nx,ny);//继续搜
            used[x][y]=0;
        }
    }
}

int main(){
    cin>>n>>m>>t;
    cin>>sx>>sy>>ex>>ey;
    sx--;sy--;ex--;ey--;
    for(int i=0;i<t;i++){
        int x1,y1;
        cin>>x1>>y1;
        x1--;y1--;
        bar.push_back({x1,y1});
    }
    dfs(sx,sy);
    cout<<cnt;
}
//这里爆栈了，问题是递归函数太深了，要减枝，首先找到死路，就是进去一定错的路，进去一定没有退路的路

