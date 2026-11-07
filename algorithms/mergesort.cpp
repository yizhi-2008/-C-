#include <iostream>
#include <vector>
using namespace std;

void insertion(vector<int>& v){
    int n=v.size();
    for(int i=1;i<n;i++){
        int j=i-1;
        int key=v[i];
        while(j>=0&&v[j]>key){
            v[j+1]=v[j];
            j--;
        }
        v[j+1]=key;
    }
}


vector<int> merge1(vector<int>& a,vector<int>& b){
    int i=0,j=0,k=0;
    int as=a.size();
    int bs=b.size();
    vector<int> tmp(as+bs);
    while(i<as&&j<bs){
        if(a[i]<=b[j]){
            tmp[k++]=a[i++];
        }else{
            tmp[k++]=b[j++];
        }
    }

    while(i<as){
        tmp[k++]=a[i++];
    }
    while(j<bs){
        tmp[k++]=b[j++];
    }

    return tmp;
}


void merge(vector<int>& v,int left,int right,int mid){
    int i=left,j=mid+1,k=0;
    vector<int> tmp(right-left+1);
    while(i<=mid&&j<=right){
        if(v[i]<=v[j]){
            tmp[k++]=v[i++];
        }else{
            tmp[k++]=v[j++];
        }
    }
    while(i<=mid)tmp[k++]=v[i++];
    while(j<=right)tmp[k++]=v[j++];
    k=0;
    for(int i=left;i<=right;i++){
        v[i]=tmp[k++];
    }
}

void mergesort(vector<int>& v,int left,int right){
    if(left>=right)return;
    int mid=left+(right-left)/2;
    mergesort(v,left,mid);
    mergesort(v,mid+1,right);
    merge(v,left,mid,right);
}