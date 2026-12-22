#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

//这道题有63个字符，可以用map来储存，但是常数开销太大了
//可以用一个int数组来映射
//需要用到两个函数进行相互转换



int id(char c){
    if(c>='A'&&c<='Z')return c-'A';
    if(c>='a'&&c<='z')return c-'a'+26;
    if(c>='0'&&c<='9')return c-'0'+52;
    return 62;
}

char chr(int n){
    if(n>=0&&n<=25)return char(n+'A');
    if(n>=26&&n<=51)return char(n+'a'-26);
    if(n>=52&&n<=61)return char(n+'0'-52);
    return ' ';
}

int gcd(int a,int b){
    //每一种元素都有映射对象，但是又是单射，单射加满射，并且数量是有限的，所以是有循环的，求出每一个字符的循环求出最小公倍数
    //其中自己射自己的循环即为1
    return b==0? a:gcd(b,a%b);
}//这是一个求最大公因数的函数，至于最小公倍数，除以在相乘就是

int maxgcd(int a,int b){
    int c=gcd(a,b);
    //cout<<c<<" "<<a/c<<" "<<b/c<<"\n";
    return (a/c)*(b/c)*c;
}

int ch[63];//这是一个储存着每一个字符的映射对象的数组
vector<vector<int>> circle(63);//如其名，没错这里便是存储一个字符的循环的东西
//值得注意的是，输入中有自己射自己，但是也有没有显式表达的，自己射自己不记录，后面用empty来判断
vector<int> num(63);//循环的大小

int main(){
    string a;
    int n;
    getline(cin,a);
    int len=(int)a.size();
    cin>>n;
    cin.ignore(10000,'\n');
    //cin.get();

    //cout<<chr(37)<<" "<<chr(43)<<" "<<chr(30)<<"\n";

    string tmp;
    for(int i=0;i<63;i++){
        ch[i]=i;
    }//提前做好自己射自己
    for(int i=0;i<n;i++){
        getline(cin,tmp);
        char ch1=tmp[1];
        char ch2=tmp[2];
        //if(ch1==ch2)continue;
        ch[id(ch1)]=id(ch2);
    }
    for(int i=0;i<63;i++){
        circle[i].push_back(i);
    }

    for(int i=0;i<=62;i++){
        int cur=ch[i];
        //cout<<cur<<"\n";
        while(cur!=i){
            circle[i].push_back(cur);
            cur=ch[cur];
        }
        num[i]=(int)circle[i].size();//记录循环大小
        //cout<<num[i]<<"\n";
    }

    //cout<<gcd(1,4);

    int best=1;
    for(int i=0;i<63;i++){
        //cout<<best<<" "<<num[i]<<"\n";
        best=maxgcd(best,num[i]);
    }
   //此时best就是循环的最大值
    //cout<<best<<"\n";
    int m;
    cin>>m;
    for(int i=0;i<m;i++){
        int x;
        cin>>x;//第x次查询，就是把所有映射都执行x次，显然题目要难，x就要大
        x%=best;//得到真实的循环次数
        cout<<"#";
        for(int i=1;i<len-1;i++){
            char tmp1;
            int cir=x%num[id(a[i])];
            int k=circle[id(a[i])][cir];
            // cout<<k<<" ";
             cout<<chr(k);
        }
        cout<<"#"<<"\n";
    }
}