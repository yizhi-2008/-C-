#include <iostream>
using namespace std;

long long stair(int,bool);

int main(){
    int n;
    cin>>n;
    bool k=1;
    long long a[114514][2]={0};
}

long long stair(int n,bool k){
    if(n==1)return 1;
    if(n==2)return 1;
    if(n==3)return 1;
    if(a[n][k]!=0)return a[n][k];
    return a[n][k]=stair(n-1,!k)+stair(n-2,!k);
}