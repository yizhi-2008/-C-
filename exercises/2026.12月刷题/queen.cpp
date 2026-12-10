#include <iostream>
#include <vector>
using namespace std;

vector<bool> zhu(14);
vector<bool> fu(28);
vector<bool> col(14);
vector<vector<int>> mp;
vector<int> path(14);
//bool has=false;

void dfs(int n,int res){//res记录了已经填好的
    if(res==n){
        mp.push_back(path);
        // for(int i=0;i<n;i++){
        //     cout<<path[i]<<" ";
        // }
        // cout<<"\n";
        return;
    }

    for(int i=1;i<=n;i++){//按照题目的意思，思路应该是按照列来，从第一行搜到最后一行,此时对应res+1行
    //  // if(col[i]||mp[(i+res)%n][(res+i)%n]||mp[abs(i-res)][abs(n+1-i+res)])
    //     if(i-res>0){
    //         if(col[i]||has[(i+res)%n][(i+res)%n]||has[i-res][n+1-i+res])continue;
    //         col[i]=true;
    //         has[(i+res)%n][(i+res)%n]=true;
    //         has[i-res][n+1-i+res]=true;
    //         path[res]=i;
    //         dfs(n,res+1);
    //         col[i]=false;
    //         has[(i+res)%n][(i+res)%n]=false;
    //         has[i-res][n+1-i+res]=false;
    //     }else{
    //         if(col[i]||has[(i+res)%n][(i+res)%n]||has[n+1-res+i][res-i]){
    //             continue;
    //         }
    //         col[i]=true;
    //         has[(i+res)%n][(i+res)%n]=true;
    //         has[n+1-res+i][res-i]=true;
    //         path[res]=i;
    //         dfs(n,res+1);
    //         col[i]=false;
    //         has[(i+res)%n][(i+res)%n]=false;
    //         has[n+1-res+i][res-i]=false;
    //     }
    // }
        if(col[i]||zhu[i+res+1]||fu[i-res+n])continue;
        col[i]=true;
        zhu[i+res+1]=true;
        fu[i-res+n]=true;
        path[res]=i;
        dfs(n,res+1);
        col[i]=false;
        zhu[i+res+1]=false;
        fu[i-res+n]=false;
}
}

int main(){
    int n;
    cin>>n;
    dfs(n,0);
  
    for(int i=0;i<3;i++){
        for(int j=0;j<n;j++){
            cout<<mp[i][j]<<" ";
        }
        cout<<"\n";
    }
      cout<<mp.size();
}