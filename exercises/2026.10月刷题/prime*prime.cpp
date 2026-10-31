#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;

int main(){
    long long n;
    cin>>n;
    long long mam;
    for(long long i=2;i<=n/2+1;i++){
        if(n%i==0){mam=i;
        break;}
    }
    
    cout<<n/mam;
}