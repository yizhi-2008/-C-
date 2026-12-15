#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n;
long long c;


int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    cin>>n>>c;
    vector<int> v(n);
    for(int i=0;i<n;i++){
        cin>>v[i];
    }
    stable_sort(v.begin(),v.end());
    int pivot=v[0]+c;
    long long cnt=0;
    for(int i=n-1;i>=0;i--){
        int b=v[i]-c;
        if(b<=0)break;
        if(binary_search(v.begin(),v.end(),b)){
            auto lo1=lower_bound(v.begin(),v.end(),b);
            auto high1=upper_bound(v.begin(),v.end(),b);

            auto lo2=lower_bound(v.begin(),v.end(),v[i]);
            auto hi2=upper_bound(v.begin(),v.end(),v[i]);
            long long cnt1=high1-lo1;
            long long cnt2=hi2-lo2;
            i=i-cnt2+1;
            cnt+=cnt2*cnt1;
        }
    }
    cout<<cnt;
}