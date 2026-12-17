#include <iostream>
#include <vector>
using namespace std;


int main(){
    int l,n,k;
    cin>>l>>n>>k;
    vector<int> sign(n);
    for(int i=0;i<n;i++){
        cin>>sign[i];
    }
    //强烈的感觉，这是一个单调的答案，用夹逼可以得到可复现的答案，二分思路
    auto check=[&](long long d){
        int cnt=0;//发现在不满足条件的两个路灯之间或者起点/终点和路灯之间，加上距离/d个路标
        for(int i=0;i<n-1;i++){
            int x=sign[i+1]-sign[i];
            // x--;
            // cnt+=x/d;
            if(x>d){
                cnt+=x/d;
            }
        }
        return cnt<=k;
    };

    long long low=0,hi=l;
    while(low+1<hi){
        long long mid=low+(hi-low)/2;
        if(check(mid)){//嗯，说明当前这个值可行，往小了搜
            hi=mid;
        }else{
            low=mid;
        }
    }
    cout<<hi;
}