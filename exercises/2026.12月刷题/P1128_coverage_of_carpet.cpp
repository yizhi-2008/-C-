#include <iostream>
using namespace std;

bool used[1025][1025];

int n;
int x,y;

void dfs(int r,int c,int n,int x1,int y1){
    if(n==1){
        int cnt=1;
        for(int i=c;i<=c+1;i++){
            for(int j=r;j<=r+1;j++){
                if(!used[j][i]){
                    cnt++;
                    continue;
                }else{//找到了，//此时，i和j可以代表坐标，r和c代表右上角的坐标
                    if(cnt==1){
                        cout<<r+1<<" "<<c+1<<" "<<1<<"\n";
                    }else if(cnt==3){
                        cout<<r+1<<" "<<c<<" "<<2<<"\n";
                    }else if(cnt==2){
                        cout<<r<<" "<<c+1<<" "<<3<<"\n";
                    }else{
                        cout<<r<<" "<<c<<" "<<4<<"\n";
                    }
                }
            }
        }
        return;
    }

    //把返回条件和处理写完了，接下来是递归关系
    //公主在哪一块，就要拿出相反的一块图，把缺的一角对准那个分块，放下
    int R=1<<(n-1);
    int C=1<<(n-1);

    if(x1<=r-1+R&&y1<=C+c-1){
        cout<<R+r<<" "<<C+c<<" "<<1<<"\n";
        used[R+r][C+c]=1;
        used[R+r-1][C+c]=1;
        used[R+r][C+c-1]=1;
        dfs(r,c,n-1,x1,y1);
        dfs(r,c+C,n-1,R+r-1,C+c);
        dfs(r+R,c,n-1,R+r,C+c-1);
        dfs(r+R,c+C,n-1,R+r,C+c);
    }else if(x1<=R+r-1&&y1>C+c-1){
        cout<<R+r<<" "<<C+c-1<<" "<<2<<"\n";
        used[R+r][C+c-1]=1;
        used[R+r-1][C+c-1]=1;
        used[R+r][C+c]=1;
        dfs(r,c,n-1,R+r-1,C+c-1);
        dfs(r,c+C,n-1,x1,y1);
        dfs(r+R,c,n-1,R+r,C+c-1);
        dfs(r+R,c+C,n-1,R+r,C+c);
    }else if(x1>R+r-1&&y1<=C+c-1){
        cout<<R+r-1<<" "<<C+c<<" "<<3<<"\n";
        used[R+r-1][C+c]=1;
        used[R+r-1][C+c-1]=1;
        used[R+r][C+c]=1;
        dfs(r,c,n-1,R+r-1,C+c-1);
        dfs(r,c+C,n-1,R+r-1,C+c);
        dfs(r+R,c,n-1,x1,y1);
        dfs(r+R,c+C,n-1,R+r,C+c);
    }else{
        cout<<R+r-1<<" "<<C+c-1<<" "<<4<<"\n";
        used[R+r-1][C+c-1]=1;
        used[R+r][C+c-1]=1;
        used[R+r-1][C+c]=1;
        dfs(r,c,n-1,R+r-1,C+c-1);
        dfs(r,c+C,n-1,r-1+R,C+c);
        dfs(r+R,c,n-1,R+r,C+c-1);
        dfs(r+R,c+C,n-1,x1,y1);
    }
}


int main(){
    cin>>n>>x>>y;
    used[x][y]=true;//虽然我觉得这一点是没有什么必要的
    dfs(1,1,n,x,y);
}