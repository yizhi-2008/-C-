#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int n,k;

int main(){
    cin>>n>>k;//k是基准
    vector<int> wood(n);
    long long S=0;
    for(int i=0;i<n;i++){
        cin>>wood[i];
        S+=wood[i];
    }

    long long low=0,hi=S+1;
    while(low<hi){
        int mid=low+(hi-low+1)/2;
       // cout<<mid<<"\n";
        long long cnt=0;
        for(int i=0;i<n;i++){
            cnt+=wood[i]/mid;
        }
       // cout<<"数量是:"<<cnt<<"\n";
        if(cnt>=k){//满足，还能再长一点
            low=mid;
            //cout<<"满足了"<<"\n";
        }else{
            hi=mid-1;
        }
    }
    cout<<low;
}