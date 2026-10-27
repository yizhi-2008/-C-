#include <iostream>
using namespace std;

int main(){
    char ch[14];
    cin.get(ch,14);
    int j=0;
    char ch1[11];
    for(int i=0;i<14;i++){
        if(ch[i]!='-'){
            ch1[j++]=ch[i];
        }
    }
    int SUM=0;
    for(int i=0;i<9;i++){
        SUM+=(i+1)*(ch1[i]-'0');   //字符乘法会隐式转化为ASCLL码
    }
    if(SUM%11==ch[12])cout<<"Right";
    else{
        for(int i=0;i<13;i++){
            cout<<ch[i];
        }
        cout<<SUM%11;
    }
}




