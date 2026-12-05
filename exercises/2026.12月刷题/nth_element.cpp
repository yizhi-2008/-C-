#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findnth(vector<int>& v,int l,int r){
    int mid=l+(r-l)/2;
    int pivot=v[mid];
    int i=l+1;int j=r;
    swap(v[l],v[mid]);
    while(true){//与快速排序不同，这里是在[l+1,r]上找，可能都不能进循环（i==j)，但是要判断v[l]和v[r]的大小来确定pivot最终放在哪里
        while(v[i]<pivot&&i<j)i++;
        while(v[j]>pivot)j--;
        if(i<j){
            swap(v[i],v[j]);
            i++;
            j--;
        }
        else break;
    }
    swap(v[l],v[j]);
    return j;
}

void nth_element(vector<int>& v,int l,int r,int k){
    int n=findnth(v,l,r);
    if(n==k)return;
    if(k>n) nth_element(v,n+1,r,k);
    else  nth_element(v,l,n-1,k);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,k;
    cin>>n>>k;
    vector<int> v(n);

    for(int i=0;i<n;i++){
        cin>>v[i];
    }
    
    nth_element(v,0,n-1,k);
    // for(int i=0;i<n;i++){
    //     cout<<v[i]<<"\n";
    // }
    cout<<v[k];

    
}