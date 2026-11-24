#include <algorithm>
#include <string>
#include <iostream>
#include <vector>
using namespace std;

int main(){
    string str;
    getline(cin,str);//cin会在空白处阶段
    int n=(int)str.size();
    vector<int> Size;
    for(int i=1;i<=n;i++){
        if(n%i==0)Size.push_back(i);
    }
    int N=(int)Size.size();
    for(int i=0;i<N;i++){
        reverse(str.begin(),str.begin()+Size[i]);//左闭右开的区间
    }
    cout<<str;

}