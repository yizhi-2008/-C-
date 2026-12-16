#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long m,n;

int main(){
    cin>>n>>m;
    vector<long long> wood(n);
    //cout<<n<<"\n";
    long long Max=0;
    for(int i=0;i<n;i++){
        cin>>wood[i];
        Max=max(Max,wood[i]);
    }
//    cout<<Max<<"\n";


    auto search=[&](long long hi){
        long long S=0;
        //cout<<hi<<"\n";
        for(int i=0;i<n;i++){
            S+=(wood[i]-hi>0 ? wood[i]-hi:0);
        }
       // cout<<S<<"\n";
        return S>=m;
    };

    long long low=1,hi=Max+1;
   // int ans;
    while(low+1<hi){//如果low+1==hi，此时是[low,hi),中间再也没有候选值了，终止，此时low就是答案
        int mid=low+(hi-low)/2;
        if(search(mid)){
            low=mid;
        }else{
            hi=mid;
        }
    }

    cout<<low;
}