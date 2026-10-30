#include <iostream>
using namespace std;

int main(){
    int k;
    cin>>k;
    int n=0;
    bool continuation=true;
    for(int i=1;continuation;i++){
         for(int j=1;j<=i;j++){
             n+=i;
             if(j+i*(i-1)/2==k)continuation=false;
         }   
    }
    cout<<n;
}