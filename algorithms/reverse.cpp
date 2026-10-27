#include <iostream>
#include <algorithm>
using namespace std;

int main(){
    int a[]={51,6,41,7,78,99};
    sort(a,a+6);
    for(int i=0;i<6;i++){
        cout<<a[i]<<" ";
    }
    return 0;
}