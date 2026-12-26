#include <iostream>
#include <vector>
using namespace std;

long long n,pw[20];
int main(){
    cin>>n;
    pw[0]=1;
    for(int i=0;i<=18;i++){
        pw[i]=pw[i-1]*10+1;
    }

    long long x=1,ct=9;
    while(ct<n){
        x++;
        ct=x*(pw[x]-pw[x-1])-pw[x-1];
    }
    n+=pw[x-1];
    long long id=(n-1)/x,w=x-(n-1)%x;
    cout<<(w==1? id:id/(pw[w-1]-pw[w-2]))%10;
    return 0;


}