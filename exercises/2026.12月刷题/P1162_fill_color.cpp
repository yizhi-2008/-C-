#include <iostream>
#include <queue>
using namespace std;

bool mp[35][35];

int map[35][35];

int dx[]={1,0,0,-1};
int dy[]={0,-1,1,0};

int main(){
    int n;
    cin>>n;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>>map[i][j];
        }
    }

    queue<pair<int,int>> q;
    
    for(int i=0;i<n;i++){
        if(mp[0][i])continue;
        if(map[0][i]==0){
            mp[0][i]=true;
            q.push({0,i});
        }
    }
    for(int i=0;i<n;i++){
        if(mp[n-1][i])continue;
         if(map[n-1][i]==0){
            mp[n-1][i]=true;
            q.push({n-1,i});
        }
    }
    for(int i=0;i<n;i++){
        if(mp[i][0])continue;
        if(map[i][0]==0){
            q.push({i,0});
            mp[i][0]=true;
        }
    }
    for(int i=0;i<n;i++){
        if(mp[i][n-1])continue;
        if(map[i][n-1]==0){
            q.push({i,n-1});
            mp[i][n-1]=true;
        }
    }
    while(!q.empty()){
        auto ele=q.front();
        q.pop();
        int x1=ele.first,y1=ele.second;
        for(int i=0;i<4;i++){
            int nx=x1+dx[i];
            int ny=y1+dy[i];
            if(nx>=0&&nx<n&&ny>=0&&ny<n){
                if(mp[nx][ny]||map[nx][ny])continue;//已经被标记了是非封闭的0，值是1也跳过
                if(map[nx][ny]==0){
                    q.push({nx,ny});
                    mp[nx][ny]=true;//如果是0那么久一定会通过0和边界的0连通
                }
            }
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(mp[i][j]){
                cout<<0<<" ";
            }else if(map[i][j]==1){
                cout<<1<<" ";
            }else{
                cout<<2<<" ";
            }
        }
        cout<<"\n";
    }
    
}

