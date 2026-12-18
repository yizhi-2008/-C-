#include <iostream>
using namespace std;

const int base=10000;

int main(){
    int n;
    cin>>n;
    int f0=1;
    int f1=1;
    int f2=2;
    int f3=5;
    if(n==1){cout<<1;return 1;}
    if(n==2){cout<<2;return 2;}
    if(n==3){cout<<5;return 5;}
    for(int i=0;i<n-3;i++){
        int tep=(2*f3+f1)%base;
        f0=f1;
        f1=f2;
        f2=f3;
        f3=tep;
    }
    cout<<f3;
    return 0;
}