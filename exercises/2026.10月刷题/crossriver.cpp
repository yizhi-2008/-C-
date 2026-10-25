#include <iostream>
using namespace std;

bool ban[25][25]={false};
long long count[25][25]={0};
void setting(int,int,bool a[][25]);
long long SUM(int,int,bool a[][25],long long b[][25]);

int main(){
    int bx,by,hx,hy;
    cin>>bx>>by>>hx>>hy;
    setting(hx,hy,ban);
    if(hx==0&&hy==0){
        cout<<0;
        return 0;
    }
    cout<<SUM(bx,by,ban,count);
}

void setting(int x,int y,bool a[][25]){
    a[x][y]=true;
    int banx[8]={1,1,2,2,-1,-1,-2,-2};
    int bany[8]={2,-2,1,-1,2,-2,1,-1};
    for(int i=0;i<8;i++){
        if(x+banx[i]>=0&&y+bany[i]>=0){
        a[x+banx[i]][y+bany[i]]=true;
        }
    }
}
long long SUM(int bx,int by,bool a[][25],long long b[][25]){
    if(bx<0||by<0) return 0;
    if(bx==0&&by==0) return 1;
    if(a[bx][by]) return 0;
    if(b[bx][by]!=0) return b[bx][by];
    return b[bx][by]=SUM(bx,by-1,a,b)+SUM(bx-1,by,a,b);
}



