#include <iostream>
#include <algorithm>
#include <vector>
#include <numeric>
using namespace std;

int main(){
    int w,x,h,SUM;
    cin>>w>>x>>h;
    SUM=w*x*h;
    int q;
    cin>>q;

    vector<vector<vector<int>>> v(w+2,vector<vector<int>>(x+2,vector<int>(h+2)));
    int x1,y1,z1,x2,y2,z2;
    for(int i=0;i<q;i++){
        cin>>x1>>y1>>z1>>x2>>y2>>z2;
       // x1--;y1--;z1--;x2--;y2--;z2--;
        v[x1][y1][z1]+=1;
        v[x1][y2+1][z2+1]+=1;
        v[x1][y1][z2+1]-=1;
        v[x1][y2+1][z1]-=1;
        v[x2+1][y1][z1]-=1;
        v[x2+1][y1][z2+1]+=1;
        v[x2+1][y2+1][z1]+=1;
        v[x2+1][y2+1][z2+1]-=1;    
    }
    for(int i=1;i<=w;i++){
        for(int j=1;j<=x;j++){
            for(int k=1;k<=h;k++){
                v[i][j][k]+=v[i-1][j][k];
            }
        }
    }
    for(int i=1;i<=w;i++){
        for(int j=1;j<=x;j++){
            for(int k=1;k<=h;k++){
                v[i][j][k]+=v[i][j-1][k];
            }
        }
    }
    for(int i=1;i<=w;i++){
        for(int j=1;j<=x;j++){
            for(int k=1;k<=h;k++){
                v[i][j][k]+=v[i][j][k-1];
            }
        }
    }
    int count1=0;
     for (int i = 1; i <= w; ++i){
      for (int j = 1; j <= x; ++j){
        for (int k = 1; k <= h; ++k){
          if (v[i][j][k] == 0) ++count1;}
        }
    }
    cout<<count1;
}