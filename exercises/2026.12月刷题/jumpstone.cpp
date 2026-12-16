#include <iostream>
#include <vector>
using namespace std;
//所以撑起整个逻辑的就三条:
// 1，答案是单调的，可以二分，继而有从答案反推看是否合理的思路
// 2，从左往右比较距离，大于当前基准的，删除的是后一个石头，也就是靠右的石头，这样可以保证前置的石头一定满足条件，而放大了后置石头的距离，使之更容易满足条件，使后续删除的石头数量更少
// 3，最后一个石头与终点的特判



int main(){
    int l,n,m;
    cin>>l>>n>>m;
    vector<int> stone(n);
    for(int i=0;i<n;i++){
        cin>>stone[i];
    }

    auto search=[&](int d){
        int remove=0;
        int last=0;
        for(auto x:stone){
            int dis=x-last;
            if(dis>=d){
                last=x;
            }else{
                remove++;
            }
            if(remove>m)return false;
        }
        if(l-last<d)remove++;
        if(remove>m)return false;
        return true;
    };

    int low=0,hi=l+1;
    while(low+1<hi){
        int mid=low+(hi-low)/2;
        if(search(mid)){
            low=mid;
        }else{
            hi=mid;
        }
    }
    cout<<low;
}