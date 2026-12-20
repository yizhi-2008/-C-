#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

vector<string> v;

void dfs(int h,int r,int n){
    if(n==1){//初始时，h==2，r==4
        v[h-2][r-3]='/';
        v[h-2][r-2]='\\';
        v[h-1][r-4]='/';
        v[h-1][r-3]='_';
        v[h-1][r-2]='_';
        v[h-1][r-1]='\\';
        return;
    }

    // int H=h>>1;//这里是在除以2
    // int R=r>>1;//错了，会跳过很多，应该是减去前一个图腾的宽度
    int H=1<<(n-1);
    int R=1<<n;
    dfs(h,r,n-1);
    dfs(h,r-R,n-1);
    dfs(h-H,r-R/2,n-1);
    
}


int main(){
    int n;
    cin>>n;
    int R=2<<n;
    int H=1<<n;
    
    v.assign(H,string(R,' '));//分配空间
    dfs(H,R,n);

    for(int i=0;i<H;i++){
        cout<<v[i]<<"\n";
    }
}