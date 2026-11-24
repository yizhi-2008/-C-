#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

int main(){
    int n;
    cin>>n;
    int Min=10,Max=0;
    double SUM=0.0;
    int x;
    for(int i=0;i<n;i++){
       cin>>x;
        SUM+=x;
        Max=max(Max,x);
        Min=min(Min,x);
    }
    SUM=SUM-Max-Min;
    cout<<fixed<<setprecision(2)<<SUM/(n-2);
    
}