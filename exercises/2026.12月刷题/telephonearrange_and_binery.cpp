
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int n,k;
string a;
long long Cnt=0;


bool dfs(vector<int>& pre,int m,int p){
    int cnt=0;
    for(int i=0;i<n;i+=m){
        int l=(i-1>=0 ? pre[i-1]:0);
        int r=(i+p-1<n)? pre[i+p-1]:pre[n-1];
       // cout<<l<<" "<<r<<"\n";
        cnt+=r-l;
    }
    //cout<<"结束了"<<"\n";
    if(cnt>k)return false;
    return true;
}


void binery_search(vector<int>& pre,int m,int l,int r){
    if(l>=r){Cnt+=l;
   // cout<<l<<"\n";
    return;}
    int mid=l+(r-l+1)/2;//这里要取上位四分点，因为二分的区间
    if(!dfs(pre,m,mid)){binery_search(pre,m,l,mid-1);}
    else binery_search(pre,m,mid,r);
}


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>k>>a;

    vector<int> pre(n+1);
    pre[0]=(a[0]=='1');
   // cout<<pre[0]<<"\n";
    for(int i=1;i<n;i++){
        pre[i]=pre[i-1]+(a[i]=='1');
        //cout<<pre[i]<<"\n";
    }

    for(int i=1;i<=n;i++){
        binery_search(pre,i,0,i);
    }
   // dfs(1,1);
    cout<<Cnt;
}