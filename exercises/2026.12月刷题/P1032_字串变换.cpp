#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

string A,B;
vector<pair<string,string>>mp;
queue<pair<string,int>> q;


int main(){
    cin>>A>>B;

    string a,b;
    while(cin>>a>>b){
        mp.push_back({a,b});
    }
    if(A==B){
        cout<<0;
        return 0;
    }

    q.push({A,0});
    while(!q.empty()){
        auto pos=q.front();
        q.pop();
        string tar=pos.first;
        int cnt=pos.second;
        if(cnt==10)continue;
        for(auto ref:mp){
            string key=ref.first,value=ref.second;
            size_t pos1=tar.find(key);
            while(pos1!=string::npos){
                string t=tar;
                t.replace(pos1,key.size(),value);
                if(t==B){
                    cout<<cnt+1;
                    return 0;
                }else{
                    q.push({t,cnt+1});
                    pos1=tar.find(key,pos1+1);
                }
            }
        }
    }
    cout<<"NO ANSWER!";
}


