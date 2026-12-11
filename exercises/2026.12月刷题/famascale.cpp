#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;


int main(){
    vector<int> bal(6);
    for(int i=0;i<6;i++){
        cin>>bal[i];
    }
    map<int,int> mp={{0,1},{1,2},{2,3},{3,5},{4,10},{5,20}};
     //cout<<bal[0]<<"\n";
    vector<int> dp(1001);
    dp[0]=1;
    for(int i=0;i<6;i++){//选出砝码的种类
        while(bal[i]-->0){
            // cout<<"执行力"<<"\n";
            for(int j=1000;j>=mp[i];j--){
                //cout<<"执行力"<<"\n";
                dp[j]+=dp[j-mp[i]];
                //cout<<dp[1]<<"\n";
            }
        }
    }
   

    int n=count(dp.begin(),dp.end(),0);
    cout<<"Total="<<1000-n;
}