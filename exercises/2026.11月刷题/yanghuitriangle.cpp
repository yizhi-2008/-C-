#include <iostream>
#include <iomanip>
using namespace std;

long long memo[10000]={0};
//long long memoC[10000]={0};

long long stair(int n){
    if(n==1||n==0)return 1;
    if(memo[n]!=0)return memo[n];
    return memo[n]=n*stair(n-1);
}

long long C(int a,int b){
    if(a==0||b==0)return 1;
    //if(memoC[]!=0)return memoC[n];
    return stair(b)/stair(b-a)/stair(a);
}

int main(){
    int n;
    cin>>n;
    for(int i=0;i<n;i++){
        for(int j=0;j<=i;j++){
            cout<<C(j,i)<<" ";
        }
            cout<<"\n";
    }
}