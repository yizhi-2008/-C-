#include <iostream>
#include <vector>
using namespace std;

void construct(vector<vector<int>>& v,int,int,int,int);

int main(){
    int N;
    cin>>N;
    vector<vector<int>> v(N,vector<int>(N));
    int m=(N-1)/2;
    v[(N-1)/2][0]=1;
    int x=m;
    int y=0;
    construct(v,x,y,2,N);
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            cout<<v[j][i]<<" ";
        }
        cout<<"\n";
    }
}

void construct(vector<vector<int>>& v,int x,int y,int n,int N){
    // if(n==N*N){return;}
    if(y==0&&x!=N-1){
        v[x+1][N-1]=n;
        if(n==N*N){return;}
        x=x+1;
        y=N-1;
        n++;
        construct(v,x,y,n,N);
    }else if(x==N-1&&y!=0){
        v[0][y-1]=n;
        if(n==N*N){return;}
        x=0;
        y=y-1;
        n++;
        construct(v,x,y,n,N);
    }else if(y==0&&x==N-1){
        v[x][y+1]=n;
        if(n==N*N){return;}
        x=x;
        y=y+1;
        n++;
        construct(v,x,y,n,N);
    }else if(x!=N-1&&y!=0){
        if(v[x+1][y-1]==0){
            v[x+1][y-1]=n;
            if(n==N*N){return;}
            x=x+1;
            y=y-1;
            n++;
            construct(v,x,y,n,N);
        }else{
            v[x][y+1]=n;
            if(n==N*N){return;}
            x=x;
            y=y+1;
            n++;
            construct(v,x,y,n,N);
        }
    }
}
