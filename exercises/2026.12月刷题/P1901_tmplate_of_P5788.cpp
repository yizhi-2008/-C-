#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n;
vector<int> h,v;
vector<int> r,l;//分别表示每一个发射站左边最近的发射站，为0的时候没有
vector<int> ener;//储存着每一个站接受的能量

int main(){
    cin>>n;
    h.resize(n);v.resize(n);r.resize(n);l.resize(n);ener.resize(n);

    for(int i=0;i<n;i++){
        cin>>h[i]>>v[i];
    }
    
    vector<int> st;
    for(int i=0;i<n;i++){
        while(!st.empty()&&h[i]>=h[st.back()])st.pop_back();
        l[i]=st.empty()? 0:st.back()+1;
        st.push_back(i);
    }
    st.clear();
    for(int i=n-1;i>=0;i--){
        while(!st.empty()&&h[i]>=h[st.back()])st.pop_back();
        r[i]=st.empty()? 0:st.back()+1;
        st.push_back(i);
    }

    for(int i=0;i<n;i++){
        if(l[i]!=0){
            ener[l[i]-1]+=v[i];
        }
        if(r[i]!=0){
            ener[r[i]-1]+=v[i];
        }
    }
    auto it=max_element(ener.begin(),ener.end());
    cout<<*it;
}