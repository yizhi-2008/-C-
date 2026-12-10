#include <iostream>
#include <vector>
#include <cstring>
using namespace std;

const int POS=20;
const int MOD=7;
const int HAS7=2;

long long dp[POS][MOD][HAS7];//核心数组，记录每种状态出现的次数
int digit[20];//记录数字的每一位，从低位开始存入

long long dfs(int pos,int mod,int has7,bool limited){
    //核心思路是从最高位开始一个位一个数地遍历
    //显然，这里并没有填入digit，而且还需要一个数来告诉你从digit的哪一个下标开始遍历
    //所以，这个函数需要由另外一个逐个填入digit并且记录最高位位置的函数调用

    //显然，这必然要是一个递归函数，毕竟dp和dsf在那里摆着
    //那首先就要写明递归结束的条件，和记忆化的条件
    if(pos<0){
        return (mod==0||has7)? 1:0;//这里继续加深对递归的理解，知道最后一位填完才开始回归给数组加数
    }

    //递归结束之前，每一层最先执行的应该是查表，这样才能最大程度减少开销
    if(!limited&&dp[pos][mod][has7]!=-1){
        return dp[pos][mod][has7];
    }//你问我为什么是-1，因为真的有些情况答案就是0，如果这个时候跳过了，就会浪费时间

    int up=limited? digit[pos]:9;
    long long res=0;
    for(int i=0;i<=up;i++){
        //每一轮循环都进行一次递归
        //更新数据，然后作为下一次调用的参数
        int newmod=(mod*10+i)%7;
        int newhas7=(has7||i==7);

        res+=dfs(pos-1,newmod,newhas7,(limited&&i==up));
    }

    if(!limited){
        dp[pos][mod][has7]=res;
    }

    return res;


}

long long manage(long long n){
    int len=0;
    while(n>0){
        digit[len++]=n%10;
        n/=10;
    }

    dfs()
}