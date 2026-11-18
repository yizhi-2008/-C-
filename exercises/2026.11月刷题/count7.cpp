#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

//这种写法只能用在计数，或者二分来查找第k个满足条件的数，以manage(i)作为参考对象就行
const int POS=20;
const int MOD=7;
const int HAS7=2;

static int dp[POS][MOD][HAS7];
int digit[20];

long long dfs(int pos,int mod,int has7,bool limit){
    if(pos<0){//递归结束判定条件
        return (has7||mod==0)? 1:0;
    }

    if(!limit&&dp[pos][mod][has7]!=-1){
        return dp[pos][mod][has7];
    }

    int up=limit? digit[pos]:9;
    long long res=0;
    for(int i=0;i<up;i++){
        int newmod=(mod*10+i)%7;
        int newhas7=(has7||i==7);
        //难的是下一层递归，limit该怎么传值，首先必须要本层受限，其次受限之后，i应该自增到了上限
        res+=dfs(pos-1,newmod,newhas7,(limit&&i==up));
    }

    if(!limit){
        dp[pos][mod][has7]=res;
    }
    

    return res;


}


long long manage(long long n){
    int len=0;
    while(n>0){
        digit[len++]=n%10;//按照从低到高的顺序储存，但是dfs要从最高位开始搜
        n/=10;
    }
    //填入最后一位，len依然会自增,最高位开始，受限
    return dfs(len-1,0,0,true);
}


int main(){
    long long start,end;
    cin>>start>>end;
    fill(dp[0][0][0],dp[0][0][0]+20*7*2,-1);

    cout<<manage(end)-manage(start);
}
