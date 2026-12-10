#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <map>
using namespace std;

map<string,int> mp={{"BangZhu",1},{"FuBangZhu",2},{"HuFa",3},{"ZhangLao",4},{"TangZhu",5},{"JingYing",6},{"BangZhong",7}};

struct bang{
    string name;
    string job;
    int con;
    int rank;
};

int main(){
    int n;
    cin>>n;

    vector<bang> v(n);
    for(int i=0;i<n;i++){
        cin>>v[i].name>>v[i].job>>v[i].con>>v[i].rank;
    }

    stable_sort(v.begin(),v.end(),[](const bang& a,const bang& b){
        int A=mp[a.job];
        int B=mp[b.job];
        A=A<=2? A:3;
        B=B<=2? B:3;
        if(A!=B)return A<B;
        if(A==2&&B==2)return false;
        return a.con>b.con;
    });

    int index=1;
    for(int i=0;i<n;i++){
        if(mp[v[i].job]==1||mp[v[i].job]==2){
            continue;
        }
        if(index<=2){
            v[i].job="HuFa";
            index++;
        }
        else if(index<=6){
            v[i].job="ZhangLao";
            index++;
        }
        else if(index<=13){
            v[i].job="TangZhu";
            index++;
        }
        else if(index<=38){
            v[i].job="JingYing";
            index++;
        }else{
            v[i].job="BangZhong";
        }
    }

    stable_sort(v.begin(),v.end(),[](const bang& a,const bang& b){
        int A=mp[a.job];
        int B=mp[b.job];
        if(A!=B)return A<B;
        return a.rank>b.rank;
    });

    for(int i=0;i<n;i++){
        cout<<v[i].name<<" "<<v[i].job<<" "<<v[i].rank<<"\n";
    }
}
