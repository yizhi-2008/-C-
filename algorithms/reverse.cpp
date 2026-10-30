#include <iostream>
#include <algorithm>
using namespace std;

int main(){
    int a[]={51,6,41,7,78,99};
    int left=0;
    int right=5;
    while(right>left){
        swap(a[left],a[right]);
        left++;
        right--;
    }
    return 0;
    for(int i=0;i<6;i++){
        cout<<a[i];
    }
}