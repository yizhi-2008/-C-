#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;


void merge(vector<int>& v,int l,int mid,int r){//本质上就是哪一个临时数组来储存排好序的部分数组[l,r],然后再映射回去
    //拿出来，再塞回去
    vector<int> tmp(r-l+1);
    int i=l;int j=mid+1;

    int k=0;
    while(i<=mid&&j<=r){
        if(v[i]<=v[j]){
            //cout<<v[i]<<"\n";
            tmp[k++]=v[i++];
            
        }
        else {
            //cout<<v[i]<<"\n";   
            tmp[k++]=v[j++];
        }
    }

    while(i<=mid)tmp[k++]=v[i++];
    while(j<=r)tmp[k++]=v[j++];

    for(int i=0;i<=r-l;i++){
        v[l+i]=tmp[i];
    }
}

void insertionsort(vector<int>& v,int l,int r){
    for(int i=l+1;i<=r;i++){
        int key=v[i];
        int j=i-1;
        while(j>=0&&v[j]>key){
            j--;
        }
        swap(v[j+1],v[i]);
    }
}

void mergesort(vector<int>& v,int l,int r){
    if(r<=l){
        insertionsort(v,l,r);
        return;
    }

    int mid=l+(r-l)/2;
    mergesort(v,l,mid);
    mergesort(v,mid+1,r);

    merge(v,l,mid,r);
}


int main(){
    int n;
    cin>>n;

    vector<int> v(n);
    for(int i=0;i<n;i++){
        cin>>v[i];
    }
    auto start=chrono::high_resolution_clock::now();
//    sort(v.begin(),v.end());

    mergesort(v,0,n-1);
    for(int i=0;i<n;i++){
        cout<<v[i]<<" ";
    }

    auto end=chrono::high_resolution_clock::now();
    double Time=chrono::duration<double>(end-start).count();
    cout<<"\n"<<"时间是："<<Time;
}