#include <iostream>
using namespace std;


int n;
long long memo[40];


int main(){
    cin>>n;
    memo[0]=1;
    memo[1]=1;
    for(int i=2;i<=n;i++){
        for(int j=1;j<=i;j++){//按照1在什么点pop分类进行状态的转移
            //内循环是1pop的位置
            memo[i]+=memo[j-1]*memo[i-j];
        }
    }
    cout<<memo[n];
} 