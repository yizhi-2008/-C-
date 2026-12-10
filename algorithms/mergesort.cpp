#include <iostream>
#include <vector>
using namespace std;

void insertionsort(vector<int>& v,int left,int right){
    for(int i=left+1;i<=right;i++){
        int key=v[i];
        int j=i-1;
        while(j>=left&&v[j]>key){
            v[j+1]=v[j];
            j--;
        }
        v[j+1]=key;
    }
}
int n=100;
vector<int> tmp(n);
//全局一个总vector来避免建造靠吓跑

void merge(vector<int>& v,int left,int mid,int right){
    int i=left,j=mid+1;
    int left1=left;
    while(i<=mid&&j<=right){
        if(v[i]<=v[j]){
            tmp[left1++]=v[i++];
        }else{
            tmp[left1++]=v[j++];
        }
    }
    while(i<=mid)tmp[left1++]=v[i++];
    while(j<=right)tmp[left1++]=v[j++];

    for(int i=left;i<=right;i++){
        v[i]=tmp[i];
    }
}


void mergesort(vector<int>& v,int left,int right){
    if(right-left<=16){
        insertionsort(v,left,right);
        return;
    }
    int mid=left+(right-left)/2;
    mergesort(v,left,mid);
    mergesort(v,mid+1,right);
    if(v[mid]<=v[mid+1])return;
    merge(v,left,mid,right);
}