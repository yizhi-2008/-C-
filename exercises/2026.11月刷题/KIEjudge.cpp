#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

struct employer{
    int K,I,E;

    bool operator<(const employer& b)const{
        if(K!=b.K)return K>b.K;
        if(I!=b.I)return I>b.I;
        return E>b.E;
    }
};



int main(){
    int N;
    cin>>N;
    vector<employer> v(N);
    for(int i=0;i<N;i++){cin>>v[i].K;}
    for(int i=0;i<N;i++){cin>>v[i].I;}
    for(int i=0;i<N;i++){cin>>v[i].E;}


    sort(v.begin(),v.end());

    int i=0;
    int count1=0;
    map<int,int> mp;
    while(i<N){
        int j=i;
        while(j<N&&v[j].K==v[i].K){
            j++;
        }
    

    vector<pair<int,int>> survivors;
    for(int k=i;k<j;k++){
            int cur_I=v[k].I;
            int cur_E=v[k].E;
            auto it=mp.upper_bound(cur_I);

            if(it!=mp.end()&&it->second>cur_E){
                count1++;
            }else{
                survivors.push_back({cur_I,cur_E});
            }
       }
    for(auto surv:survivors){
        int cur_I=surv.first;
        int cur_E=surv.second;

        auto it=mp.lower_bound(cur_I);
        if(it!=mp.end()&&it->first==cur_I){
            if(it->second>=cur_E){
                continue;
            }else{
                mp.erase(it);
            }
        }

         it = mp.lower_bound(cur_I);
        while(it!=mp.begin()){
            auto pre_it=prev(it);
            if(pre_it->second<=cur_E){
                mp.erase(pre_it);
            }else{
                break;
            }
        }
        mp[cur_I]=cur_E;
    }   
    i=j;
    }
    cout<<count1;
}