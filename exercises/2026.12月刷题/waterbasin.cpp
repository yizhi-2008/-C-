#include <iostream>
#include <vector>
#include <string>
using namespace std;

int count=0;
//bool has=false;
int n,m;
vector<string> mp(101);

int dx[8]={1,1,1,0,0,-1,-1,-1};
int dy[8]={-1,0,1,-1,1,-1,0,1};

vector<vector<bool>> used(101,vector<bool>(101));
void dfs(int x,int y){
   // has=false;

  //  cout<<"执行了"<<"\n";
    for(int i=0;i<8;i++){
      //  x+=dx[i];//cout<<x<<"\n";
       // y+=dy[i];//cout<<y<<"\n";
        if(x+dx[i]>=0&&x+dx[i]<=n-1&&y+dy[i]>=0&&y+dy[i]<=m-1){
            if(used[x+dx[i]][y+dy[i]])continue;
            used[x+dx[i]][y+dy[i]]=true;
          //  cout<<x<<" "<<y<<"\n";
            if(mp[x+dx[i]][y+dy[i]]=='W'){
                dfs(x+dx[i],y+dy[i]);
                //cout<<count<<"\n";
            }
        }
    }
    
}
//嗯嗯嗯，九宫格里面的水方格都被认定为是同一个水塘，我先去搜，用遍历搜索去调用dfs,会把所有已经搜索过的区域都打上used标签
//防止重复搜索，在dfs内部用循环遍历所有没有每标记过的方格，如果有W就继续，如果一个都没有就count++ return,所以这里回溯的变
//量就是has

int main(){
    cin>>n>>m;
   // n--;
    //m--;
    
    for(int i=0;i<n;i++){
        cin>>mp[i];
    }
    // for(auto x:mp){
    //     cout<<x<<"\n";
    // }
//int k=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
          //  k++;
           // cout<<count<<"\n";//破案了，就是好像这个continue没有发挥作用
            if(used[i][j])continue;//不管是水方格还是旱地，已经被搜索过了就不去搜了
            used[i][j]=true;//没有被搜过就标记为搜过
            if(mp[i][j]=='W'){//如果是水地，就展开搜索,把所有同属于一片的水域都标记，这个时候count++
                dfs(i,j);
                count++;
            }
        }
    }

    cout<<count;
    
}