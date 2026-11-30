//顺时针和逆时针旋转，就是先逐行反转还是先转置的区别
//局部的转置，先移到一个对称的位置，最好理解的是把左上角移到原点（0,0）

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void print(vector<vector<int>>& v,int n){
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cout<<v[i][j]<<" ";
        }
        cout<<"\n";
    }
}


void resmooth(vector<vector<int>>& v,int x,int y,int r){//z==1,逆时针旋转，先reverse，再转置
    for(int i=x-r;i<=x+r;i++){
        reverse(v[i].begin()+y-r,v[i].begin()+y+r+1);//这里加1，因为reverse作用的区间是左闭右开
    }

    for(int i=x-r;i<x+r;i++){
        for(int j=i+y-x+1;j<=y+r;j++){
            swap(v[i][j],v[j-y+x][i-x+y]);
        }
    }
    
}

void smooth(vector<vector<int>>& v,int x,int y,int r){
    for(int i=x-r;i<x+r;i++){
        for(int j=i+y-x+1;j<=y+r;j++){
            swap(v[i][j],v[j-y+x][i-x+y]);
        }
    }

    for(int i=x-r;i<=x+r;i++){
        reverse(v[i].begin()+y-r,v[i].begin()+y+r+1);
    }
}



int main(){
    int n,m;
cin>>n>>m;

   // n=3;
    
    vector<vector<int>> v(n,vector<int>(n));
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            v[i-1][j-1]=(i-1)*n+j;
        }
    }

    //print(v,n);
    
    int x,y,r,z;
    for(int i=0;i<m;i++){
        cin>>x>>y>>r>>z;
        x--;
        y--;
        if(z==1){
            resmooth(v,x,y,r);
        }else{
            smooth(v,x,y,r);
        }
    }

    print(v,n);
   
}