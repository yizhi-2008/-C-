#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n;
vector<int> h;
vector<int> l,r;
//vector<int> see;

int main(){
    cin>>n;
    h.resize(n);
    l.resize(n);r.resize(n);
    //see.resize(n);

    for(int i=0;i<n;i++){
        cin>>h[i];
    }
    
    vector<int> st;
    for(int i=0;i<n;i++){
        while(!st.empty()&&h[i]>h[st.back()])st.pop_back();
        l[i]=st.empty()? 0:st.back()+1;
        st.push_back(i);
    }
    st.clear();
    for(int i=n-1;i>=0;i--){
        while(!st.empty()&&h[i]>h[st.back()])st.pop_back();
        r[i]=st.empty()? 0:st.back()+1;
        st.push_back(i);
    }

    long long cnt=0;
    // for(int i=0;i<n;i++){
    //     cout<<l[i]<<" "<<r[i]<<"\n";
    // }
    for(int i=0;i<n;i++){
        int L,R;
        if(l[i]==0){
            L=i;
        }else{
            L=i+1-l[i]-1;
        }
        if(r[i]==0){
            R=n-i-1;
        }else{//有遮挡
            R=r[i]-i-1-1;
        }
       // cout<<L<<" "<<R<<"\n";
        cnt+=R;
    }
    cout<<cnt;
}