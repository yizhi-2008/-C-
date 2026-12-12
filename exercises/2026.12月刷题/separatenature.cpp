#include <iostream>
#include <vector>
using namespace std;

int n;
vector<int> path;
void dfs(int m,int res){
    if(res==0){
        bool first=true;
        for(auto x:path){
            if(first){
                first=false;
                cout<<x;
            }
           else cout<<"+"<<x;
        }
        cout<<"\n";
    }
    for(int i=m;i<=res;i++){
        if(i==n)continue;
        path.push_back(i);
        dfs(max(m,i),res-i);
        path.pop_back();
    }
}


int main(){
    cin>>n;
    dfs(1,n);
}