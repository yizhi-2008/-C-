#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void quicksort(int,int,vector<int>& a);
int main(){
    int n;
    cin>>n;
    int x;  
    vector<int> v;
    while(cin>>x){
        v.push_back(x);
    }
    int right=(int)v.size()-1;
    int left=0;
    quicksort(left,right,v);
    for(int i=0;i<(int)v.size()-1;i++){
        cout<<v[i]<<" ";
    }
    cout << v[(int)v.size()-1];
}


void quicksort(int left,int right,vector<int>& a){
    if(left>=right)return;
    int i=left;        //保证了要排好序的边界不变
    int j=right;
    int base = i+(j-i)/2;
    int pivot=a[base];
    bool again = true;
    while(again){
        again=false;
    
    while(a[i]>pivot)i++;
    while(a[j]<pivot)j--;
    if(i<=j){
        swap(a[i],a[j]);
        i++;
        j--;
        again=true;
    }
}
    quicksort(left,j,a);
    quicksort(i,right,a);
}