#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(){
    int r,c,k;
    cin>>r>>c>>k;

    vector<string> mp(r);
    for(int i=0;i<r;i++){
        cin>>mp[i];
    }

    int count=0;
    vector<int> line;
    //先搜行
    for(int i=0;i<r;i++){
        int l=0;
        for(int j=0;j<c;j++){
            if(mp[i][j]=='.'){
                l++;
            }else{
                if(l>=k)
                line.push_back(l);
                l=0;
            }
            if(j==c-1){
            if(l>=k)line.push_back(l);
            }
        }
    }
    //再搜列
    for(int i=0;i<c;i++){
        int l=0;
        for(int j=0;j<r;j++){
            if(mp[j][i]=='.'){
                l++;
            }else{
                if(l>=k)
                    line.push_back(l);
                l=0;
            }
            if(j==r-1){
                if(l>=k)line.push_back(l);
            }
        }
    }

    for(auto x:line){
        count+=x-k+1;
    }
    if(k==1)count/=2;
    cout<<count;
}