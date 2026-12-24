#include <iostream>
#include <vector>
#include <string>
using namespace std;


vector<pair<string,string>> mp;

int best=100000000;

string A,B;

bool ok=false;

void dfs(int cnt,string a){
    if(cnt>=best)return;
    if(a==B){
        ok=true;
        best=min(cnt,best);
        return;
    }
    if(cnt==10){
        return;
    }
    
    for(auto ref:mp){
        string tmp=a;
        string key=ref.first,value=ref.second;
        size_t pos=a.find(key);
        if(pos!=string::npos){
            tmp.replace(pos,key.size(),value);
        }
        dfs(cnt+1,tmp);
    }
}

int main(){
    cin>>A>>B;

    string b1,b2;
    while(cin>>b1>>b2){
        mp.push_back({b1,b2});
    }

    dfs(0,A);
    if(!ok)cout<<"NO ANSWER!";
    else cout<<best;
    return 0;
}
