#include <iostream>
#include <cmath>
using namespace std;

bool isprime(int);
bool ispalindromes(int);

int main(){
    int a,b;
    cin>>a>>b;
    for(int i=a;i<=b;i++){
        if(ispalindromes(i)&&isprime(i)){//&&：为了节省运算开支，当&&的前者是false，程序不会去判断后者
            cout<<i<<"\n";
        }
    }
}
bool isprime(int n){
    bool judge=true;
    for(int i=2;i<=ceil(sqrt(n));i++){
        if(n%i==0){
            judge=false;
            break;
        }
    }
    return judge;
}

bool ispalindromes(int n){
    int k=n;
    int N=0;
    while(n>0){
        N=N*10+n%10;
        n/=10;
    }
    return N==k;
}