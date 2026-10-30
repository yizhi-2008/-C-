#include <iostream>
#include <cmath>
using namespace std;

int main(){
    int k;
    cin>>k;
    double count=0.0;
    double i;
    for(i=1.0;count<=k;){//这里要用<=,因为题目要求总和大于k
        count+=1.0/i;
        i++;
    }
    cout<<(int)i-1;
}