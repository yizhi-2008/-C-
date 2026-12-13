#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> seek(100000);
vector<int> ans(100000);

int main(){
    int n,m;
    cin>>n>>m;
    int l,r;
    for(int i=0;i<m;i++){
        cin>>l>>r;
        seek[r].push_back(l);
    }

    for(int i=n;i>=1;i--){
       // cout<<"执行了"<<"\n";
        if(ans[i])continue;
        ans[i]=i;
     //   cout<<i<<" "<<ans[i]<<"\n";//本来是4，在处理3的时候又变回去了
        vector<int> help={i};
        while(!help.empty()){
            int x=help.back();
            help.pop_back();
            for(int ele:seek[x]){
                if(ans[ele])continue;
                ans[ele]=i;
                help.push_back(ele);
            }
        }
    }
    for(int i=1;i<=n;i++){
        cout<<ans[i]<<" ";
    }
}