#include <iostream>
#include <vector>
using namespace std;

void siftdown(vector<int>& v,int n,int i){
    int largest=i;
    int left=2*i+1,right=2*i+2;
    while(true){
        if(left<n&&v[left]>v[i]){
            largest=left;
        }
        if(right<n&&v[right]>v[largest]){
            largest=right;
        }
        if(largest=i)break;
        swap(v[i],v[largest]);
    }
}

