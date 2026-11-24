#include <iostream>
#include <algorithm>
using namespace std;

bool sortagain(int a,int b){
    return a>b;
}

int main(){
    int n;
    cin>>n;
    int a[600100]={0};
    int l,r;
    for(int i=0;i<n;i++){
        cin>>l>>r;
        for(int j=l;j<=r;j++){
            a[j]++;
        }
    }
    //sort(a,a+600100,sortagain);
    int b[600001]={0};
    for(int i=0;i<600100;i++){
        b[a[i]]++;
    }
    for(int i=1;i<=n;i++){
        
            cout<<b[i]<<" ";
        
    }

    
}