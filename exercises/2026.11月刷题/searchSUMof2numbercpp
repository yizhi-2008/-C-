#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int n;
    cin>>n;
    vector<int> v;
    bool a[20005]={false};
    int x;
    for(int i=0;i<n;i++){
        cin>>x;
        v.push_back(x);
    }
    for(int i=0;i<n-1;i++){
        for(int j=i+1;j<n;j++){
            a[v[i]+v[j]]=true;
        }
    }
    int count1=0;
    for(int i=0;i<n;i++){
        if(a[v[i]])count1++;
    }
    cout<<count1;
}
