#include <iostream>
#include <vector>
using namespace std;

int dhx[]={1,1,2,2,-1,-1,-2,-2};
int dhy[]={-2,2,-1,1,-2,2,-1,1};
bool board[25][25]={false};//可以有零，上限已经确定了就是B的坐标
int bx,by,hx,hy;

long long memo[25][25];

long long dfs(int x,int y){
     if(x<0||y<0)return 0;
    if(memo[x][y]!=0)return memo[x][y];
    //if(x<0||y<0)return 0;
    if(board[x][y])return 0;
    return memo[x][y]=dfs(x-1,y)+dfs(x,y-1);
}

int main(){   
    cin>>bx>>by>>hx>>hy;


    board[hx][hy]=true;
    for(int i=0;i<8;i++){
        int nx=hx+dhx[i];int ny=hy+dhy[i];
        if(nx>=0&&nx<=bx&&ny>=0&&ny<=by){
            board[nx][ny]=true;
           // cout<<"执行了: "<<nx<<" "<<ny<<"\n";
        }
    }

    memo[0][0]=1;
    cout<<dfs(bx,by);

    
}