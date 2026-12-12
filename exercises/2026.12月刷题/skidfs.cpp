#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int r,c;
int dx[4]={1,-1,0,0};
int dy[4]={0,0,-1,+1};
int memo[101][101];
vector<vector<int>> mp(101,vector<int>(101));

int dfs(int x,int y){
    int best=0;
     if(memo[x][y]!=-1)return memo[x][y];
    for(int i=0;i<4;i++){
        int nx=x+dx[i],ny=y+dy[i];
        if(nx>=0&&nx<r&&ny>=0&&ny<c&&mp[nx][ny]<mp[x][y]){
            best=max(best,1+dfs(nx,ny));
        }
    }
   
    return memo[x][y]=best;
}

int main(){
    fill(&memo[0][0],&memo[0][0]+101*101,-1);
    cin>>r>>c;
    
    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            cin>>mp[i][j];
        }
    }
    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            dfs(i,j);
        }
    }
    int M=0;
     for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            M=max(M,memo[i][j]);
        }
    }
    cout<<M+1;
    
    
}