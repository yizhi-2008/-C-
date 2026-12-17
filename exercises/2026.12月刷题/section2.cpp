#include <iostream>
#include <vector>
using namespace std;

int n,m;

int main(){
    cin>>n>>m;
    vector<int> num(n);
    
    for(int i=0;i<n;i++){
        cin>>num[i];
        //prefix[i]=(i-1>0? prefix[i-1]:0)+num[i];
    }//这个前缀和数组是包含本身的前置数字

    auto check=[&](long long d){
        int sec=0;//注意到只要满足大分区都小于d，小分区一定都满足，所以分段可以小于等于m
       // int percnt=0;//其实也不要这个，只需要每个点单独判断是否大于d。大于就直接returnfalse
        long long last=0;
        for(int i=0;i<n;i++){
            if(last+num[i]<=d){
                last+=num[i];
            }else{
                if(num[i]>d)return false;
                else {
                    last=num[i];
                    sec++;
                }
            }
        }
       // cout<<d<<"\n";
        //cout<<sec<<"\n";
        return sec<=m-1;
    };

    int low=0,hi=1000000000;
    while(low+1<hi){//low+1>=hi,[low,hi),已经没有候选者了
        int mid=low+(hi-low)/2;
        if(check(mid)){
            hi=mid;
        }else{
            low=mid;
        }
    }
    cout<<hi;
}