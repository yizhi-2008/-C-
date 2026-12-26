#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n;
vector<int> comfort;//感受值
vector<int> l,r;
vector<long long> sat;

int main(){
    cin>>n;
    comfort.resize(n);
    l.resize(n);
    r.resize(n);
    for(int i=0;i<n;i++){
        cin>>comfort[i];
    }
    
    //把每一天都作为最不舒适那一天，遍历区间
    vector<int> st;
    for(int i=0;i<n;i++){
        while(!st.empty()&&comfort[i]<=comfort[st.back()]){
           // cout<<st.back()<<"\n";
            st.pop_back();
        }//找出第一个比comfort[i]小的
        l[i]=st.empty()? 0:st.back()+1;
        st.push_back(i);//里面都是对应下标
    }
    st.clear();
    for(int i=n-1;i>=0;i--){
        while(!st.empty()&&comfort[i]<=comfort[st.back()])st.pop_back();
        r[i]=st.empty()? 0:st.back()+1;
        st.push_back(i);
    }
    // cout<<"\n\n\n";
    // for(int i=0;i<n;i++){
    //     cout<<l[i]<<" "<<r[i]<<"\n";
    // }
    // cout<<"\n\n\n";
    sat.resize(n);
    for(int i=0;i<n;i++){//l和r减一就是下标了
        int L=l[i],R=r[i];
        int Ls=0,Rs=0;
        if(L==0){//0代表没有，所以就是全部累加
            for(int j=0;j<i;j++){
                Ls+=comfort[j];
            }
        }else{
            for(int j=L;j<i;j++){
                Ls+=comfort[j];
            }
        }
        if(R==0){
            for(int j=n-1;j>i;j--){
                Rs+=comfort[j];
            }
        }else{
            for(int j=R-2;j>i;j--){
                Rs+=comfort[j];
            }
        }
        //cout<<Ls<<" "<<Rs<<"\n";
        sat[i]=(Ls+Rs+comfort[i])*comfort[i];
    }
    // cout<<"\n";
    
    
    // for(int i=0;i<n;i++){
    //     cout<<sat[i]<<"\n";
    // }
    auto it=max_element(sat.begin(),sat.end());
    cout<<*it;
}