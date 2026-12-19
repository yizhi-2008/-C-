#include <iostream>
#include <vector>
#include <string>
using namespace std;

string dfs(int n){
    if(n==1)return "2(0)";
    if(n==2)return "2";

    vector<int> v;
    int t=n;
    int cnt=0;//记录二进制下的位数
    while(t>0){
        cnt++;
        v.push_back(t&1);
        t>>=1;//右位移一个，相当于整除2
    }
    string re="";
    for(int i=cnt-1;i>=0;i--){//从高位开始构造
        if(v[i]==0)continue;
        if(!re.empty())re+="+";//当不是最高位时，前置加一个+
        if(i==0)re+="2(0)";
        else if(i==1)re+="2";//这里和后面不一样了，这里下标代表着二进制下的指数幂，和n==1的意义完全不同
        else re+="2("+dfs(i)+")";//但是这里有回去了，比如当i==2的时候，它不会被前置截停，而是化为10（2）进入循环，这很有意义
    }
    return re;
}



int main(){
    int n;
    cin>>n;
    cout<<dfs(n);
}