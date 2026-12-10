#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

struct prime{
    int id;
    int pw;
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    cin>>n;
    vector<prime> v;
    v.reserve(1000);

    long long n1=n;

    int j=0;
    double k=ceil(sqrt(n));
    for(int i=2;i<=k;i++){
        if(n1%i==0){
            v.push_back({i,1});
            n1/=i;
            while(n1%i==0){
                v[j].pw++;
                n1/=i;
            }
            j++;
        }
        if(n1==1)break;
    }
    if(n1!=1)v.push_back({n1,1});

    

    sort(v.begin(),v.end(),[](const prime& a,const prime& b){
        if(a.pw!=b.pw)return a.pw>b.pw;
        return a.id>b.id;

    });

    for(auto p:v){
        cout<<p.id<<":"<<p.pw<<"\n";
    }
}