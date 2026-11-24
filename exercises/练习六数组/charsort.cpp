#include <iostream>
#include <string>
using namespace std;

int main(){
    int n;
    cin>>n;
    char * p=new char[n+1];
    p[n]='0';
    for(int i=0;i<n;i++){
      cin>>p[i];
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n-i-1;j++){
            if(p[j]<p[j+1]){
                swap(p[j],p[j+1]);
            }
        }
    }
    for(int i=0;i<n;i++){
        cout<<p[i];
    }
}