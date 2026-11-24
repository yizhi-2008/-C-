#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

int main(){
    int A,B,C;
    cin>>A>>B>>C;
    unordered_map<char,int> v;
    string s;
    cin>>s;
    v['A']=A;
    v['B']=B;    //注意字符用单引号
    v.insert({'C',C});
    cout<<v.at(s[0])<<" "<<v.at(s[1])<<" "<<v.at(s[2]);
}