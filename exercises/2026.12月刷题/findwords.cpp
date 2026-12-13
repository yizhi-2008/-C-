#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

int dx[8]={1,1,1,0,0,-1,-1,-1};
int dy[8]={-1,0,1,-1,1,-1,0,1};
string tar="yizhong";

int n;
int cnt=0;
vector<string> matr(101);
vector<pair<int,int>> path(7);
vector<vector<pair<int,int>>> S;

void dfs(int x,int y,int idx,int ori){
    path[idx]={x,y};
    idx++;
    if(idx==1){
    for(int i=0;i<8;i++){
        int nx=x+dx[i],ny=y+dy[i];
        if(nx>=0&&nx<n&&ny>=0&&ny<n){
            if(matr[nx][ny]==tar[idx]){
                //cout<<"执行了"<<"\n";
                if(idx==6){
                    path[idx]={nx,ny};
                 //   cout<<"执行了"<<"\n";
                    cnt++;
                   S.push_back(path);
                   return;
                          }
                dfs(nx,ny,idx,i);
            }
        }
    }
}
    else{
        int nx=x+dx[ori],ny=y+dy[ori];
         if(nx>=0&&nx<n&&ny>=0&&ny<n){
            if(matr[nx][ny]==tar[idx]){
               // cout<<"执行了"<<"\n";
                if(idx==6){
                    path[idx]={nx,ny};
                   // cout<<"执行了"<<"\n";
                    cnt++;
                   S.push_back(path);
                   return;
                          }
                dfs(nx,ny,idx,ori);
            }
        }
    }
}

int main(){
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>matr[i];
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(matr[i][j]=='y'){
                dfs(i,j,0,0);
            }
        }
    }
  //  cout<<S.size()<<"\n";
    // for(int i=0;i<n;i++){
    //     cout<<matr[i]<<"\n";
    // }

    int used[101][101]={0};
    for(auto x:S){
        for(auto y:x){
           int x1=y.first,y1=y.second;
            used[x1][y1]=1;
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(used[i][j])cout<<matr[i][j];
            else cout<<"*";
        }
        cout<<"\n";
    }
}