#include <vector>
#include<algorithm>
#include <iostream>
using namespace std;

int main(){
    int n;
    cin>>n;
    vector<int> v;
    int x;
    for(int i=0;i<n;i++){
        cin>>x;
        v.push_back(x);
    }
    sort(v.begin(),v.end());
    cout<<v[n-1]<<" "<<v[0];
}