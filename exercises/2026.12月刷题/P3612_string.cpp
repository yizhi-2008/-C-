#include <iostream>
#include <string>
using namespace std;

int main(){
    string a;
    long long n;
    cin>>a>>n;

    long long l=a.size();
    while(l<n){
        l*=2;
    }

    while(true){
        long long half=l/2;
        if(n>half){
            n-=half;
            if(n==1)n==half;
            if(n>=2)n=n-1;
        }
        l/=2;
        if(l==a.size())break;
    }
    //cout<<a<<"\n";
    cout<<a[n-1];
}