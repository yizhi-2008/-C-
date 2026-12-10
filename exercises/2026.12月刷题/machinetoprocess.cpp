#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int m,n;
    cin>>m>>n;//机器数和工件数，同时m也是工序数

    vector<int> order(n*m);//加工的顺序

    for(int i=0;i<m*n;i++){
        cin>>order[i];
    }

    vector<vector<int>> work(n+1,vector<int>(m+1));//前n行，依次记录每个工件的每一道工序的加工机器
    vector<vector<int>> time(n+1,vector<int>(m+1));//后n行，依次记录每个工件的每一道工序的加工时间

    vector<int> step(n+1,1);//vector的初始值是零，默认从第零到工序开数
    vector<int> finish(n+1);//记录的是每一个工件上一道工序停止的时间
    vector<vector<bool>> busy(m+1,vector<bool>(10000,0));//单个机器加工所有工件的上限就只有8000，记录每一个机器是否在忙

    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cin>>work[i][j];
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cin>>time[i][j];
        }
    }
    int ans=0;
    //加工的顺序是固定的，实际上就是在插入区间，起点是0，终点是最大的点，时间是二者的差值
    for(int i=0;i<n*m;i++){
        int o=order[i];//顺序:加工的工件编号
        //约束条件之一是每一个工件的每一道工序必须依次进行，必须用一个数组来记录每一个工件到底加工到了哪一步
        //还需要一个数组来记录上一道工序的结束点，作为这一道工序开始点
        int s=step[o]++;//取完工序数就自增进入下一道工序
        int t=time[o][s];//取出加工的时间
       // cout<<t<<"\n";
        int w=work[o][s];//取出加工的机器
        int f=finish[o];//不要忘记更新这个
       // cout<<f<<"\n";
        while(true){//这里要开始搜索从f+1开始，这个机器是否有符合长度为t的区间，为什么不从这个机器最新的那个忙的时间点开始呢
            bool valid=true;
            for(int j=f+1;j<f+1+t;j++){
                if(busy[w][j]){
                    valid=false;
                    f=j;//前置的区间失败了，要从后面开始找，其实按照常理，这里就应该break了，然后从新的f开始，但反正流程一样
                    continue;
                  //  cout<<f<<"\n";
               }
                //cout<<f<<"\n";
            }
            //cout<<1<<"\n";
             if(valid)break;  
          
        }
    //    cout<<f<<"\n";
        //搜到了第一个合法区间，开始更新数值
       finish[o]=f+t;//结束时间，工序序号已经更新了
        for(int k=f+1;k<f+1+t;k++){
            busy[w][k]=1;
        }
        ans=max(ans,f+t);
        //cout<<ans<<"\n";
    }
    cout<<ans;
}