#include <iostream>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

int main(){
    int n;
    cin>>n;
    vector<vector<string>> v={
        {"XXX","X.X","X.X","X.X","XXX"},
        {"..X","..X","..X","..X","..X"},
        {"XXX","..X","XXX","X..","XXX"},
        {"XXX","..X","XXX","..X","XXX"},
        {"X.X","X.X","XXX","..X","..X"},
        {"XXX","X..","XXX","..X","XXX"},
        {"XXX","X..","XXX","X.X","XXX"},
        {"XXX","..X","..X","..X","..X"},
        {"XXX","X.X","XXX","X.X","XXX"},
        {"XXX","X.X","XXX","..X","XXX"}
    };
    string a;
    cin>>a;
    vector<int> v1;
    for(int i=0;i<n;i++){
        v1.push_back(a[i]-'0');
    }
    for(int i=0;i<5;i++){
        for(int j=0;j<n;j++){
           cout<<(v[v1[j]][i]);
           //这里我本来是确定数组的时候是用的小写x，想用toupper转，但遇到太多坑了，1，接受对象是char 2，输出结果是int，又要转成char 3，string不能直接转为char
           // cout<<static_cast<char>(toupper(static_cast<unsigned char>(v[v1[j]][i])));
            if(j!=n-1){
                cout<<".";
            }
        }
        cout<<"\n";
    }
}