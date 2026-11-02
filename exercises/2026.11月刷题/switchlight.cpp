#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

int main(){
    int n;
    double a1;
    int t;
    bool a[2000001]={false};
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>a1>>t;
        for(int j=1;j<=t;j++){
            a[(int)floor(j*a1)]=!a[(int)floor(j*a1)]; //这是我犯错的地方，因为floor这类的函数返回值都是传入什么类型就返回什么类型，而下标要int，所有要强转
        }
    }
    for(int i=1;i<2000001;i++){
        if(a[i]){cout<<i;break;}
    }
}
    