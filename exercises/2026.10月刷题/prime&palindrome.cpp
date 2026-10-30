#include <iostream>
#include <cmath>
#include <chrono>
using namespace std;

bool isprime(int);
bool ispalindromes(int);

int main(){
    int a,b;
    cin>>a>>b;
    auto start=chrono::high_resolution_clock::now();
    for(int i=a;i<=b;i++){
      //  if(ispalindromes(i)&&isprime(i)){//&&：为了节省运算开支，当&&的前者是false，程序不会去判断后者
      if(isprime(i)&&ispalindromes(i)){
            cout<<i<<"\n";
        }
    }
    auto end=chrono::high_resolution_clock::now();
    double times=chrono::duration<double>(end-start).count();
    cout<<"时间："<<times<<endl;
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