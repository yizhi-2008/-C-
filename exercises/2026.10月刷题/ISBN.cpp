#include <iostream>
using namespace std;

int main(){
    char ch[14];
    cin.get(ch,14);
    int j=0;
    char ch1[11];
    for(int i=0;i<14;i++){
        if(ch[i]!='-'){
            ch1[j++]=ch[i]; //先赋值后自增
        }
    }
    int SUM=0;
    for(int i=0;i<9;i++){
        SUM+=(i+1)*(ch1[i]-'0');   //字符乘法会隐式转化为ASCLL码
    }
  
    char MODE;
    MODE=SUM%11==10? 'X':SUM%11+'0'; //可以预见，用char接收一个整数，也会隐式转化为一个char，因此要加上‘0’
      if(MODE==ch[12])cout<<"Right";
    else{
        for(int i=0;i<12;i++){   //不小心把整个数组都遍历了
            cout<<ch[i];
        }
        cout<<MODE;
    }
}




