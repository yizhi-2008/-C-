#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <set>
#include <cmath>
using namespace std;

struct student{
    string name;
    int c,m,e;
    int SUM=0;

    
};

int main(){
    int n;
    cin>>n;
    vector<student> v(n);
    set<pair<string,string>> st;
    for(int i=0;i<n;i++){
        cin>>v[i].name>>v[i].c>>v[i].m>>v[i].e;
        v[i].SUM=v[i].c+v[i].m+v[i].e;
    }
    for(int i=0;i<n-1;i++){
        for(int j=i+1;j<n;j++){
            if(abs(v[i].SUM-v[j].SUM)<=10&&abs(v[i].c-v[j].c)<=5&&abs(v[i].m-v[j].m)<=5&&abs(v[i].e-v[j].e)<=5){
                if(v[i].name<v[j].name){
                    st.insert({v[i].name,v[j].name});
                }else{
                    st.insert({v[j].name,v[i].name});
                }
            }
        }
    }
    auto it=st.begin();
    while(it!=st.end()){
        cout<<(it)->first<<" "<<(it)->second<<"\n";
        it++;
    }
    
    
}