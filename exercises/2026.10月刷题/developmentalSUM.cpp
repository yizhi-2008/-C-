#include <iostream>
using namespace std;


//国王将金币作为工资，发放给忠诚的骑士。第一天，骑士收到一枚金币；之后两天（第二天和第三天），每天收到两枚金币；
// 之后三天（第四、五、六天），每天收到三枚金币；之后四天（第七、八、九、十天），每天收到四枚金币……；这种工资发放模式会一直
// 这样延续下去：当连续 n 天每天收到 n 枚金币后，骑士会在之后的连续 n+1 天里，每天收到 n+1 枚金币。
//请计算在前 k 天里，骑士一共获得了多少金币。
int main(){
    int k;
    cin>>k;
    int n=0;
    bool continuation=true;
    for(int i=1;continuation;i++){
         for(int j=1;j<=i;j++){
             n+=i;
             if(j+i*(i-1)/2==k){continuation=false;break;}
         }   
    }
    cout<<n;
}