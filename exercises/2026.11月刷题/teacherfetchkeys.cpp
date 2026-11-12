#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
#include <chrono>
using namespace std;

// struct teacher{
//     int keynum;
//     int start;
//     int duration;    
// };

struct event{
    int time;//时间点，用来为时间排序
    int waiting;//待处理的物品的编号
    bool fetch;//是还还是拿，true是拿，false是还

    bool operator<(const event& b)const{
        if(time!=b.time)return time<b.time;
        if(fetch!=b.fetch)return b.fetch;//还的先操作，也就是false的排在前面
        return waiting<b.waiting;//时间都一样且一起还，那小号先还
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N,K;
    cin>>N>>K;

    //先把钥匙挂好
    //同时弄一个快速查找的数组，数组下标对应物品的编号，数组的值对应物品在储物箱的位置
    vector<int> key(N+1);
    vector<int> pos(N+1);
    for(int i=1;i<=N;i++){
        key[i]=i;
        pos[i]=i;
    }

    int w,s,c;
    int k=0;
    vector<event> Event(2*K);//储存时间，之后排序
    for(int i=0;i<K;i++){
        cin>>w>>s>>c;
      //  int end=s+c;
        Event[k].waiting=w;
        Event[k].time=s;
        Event[k++].fetch=true;
        Event[k].waiting=w;
        Event[k].time=s+c;
        Event[k++].fetch=false;
    }
    sort(Event.begin(),Event.end());

    //现在是要一个弄一个有序数组，记录哪些位置现在是空的
    priority_queue<int,vector<int>,greater<int>> emptypos;
    //建造完了就开始遍历event，要完成的操作：还/拿，储物箱的改变(只有在还的时候操作)，记录物品位置数组改变(同上)，优先队列维护，


    auto start=chrono::high_resolution_clock::now();




    for(int i=0;i<2*K;i++){
        //先看看我要取还是拿,
        if(Event[i].fetch){//true进入，这个时候是拿
            //拿哪一个
            emptypos.push(pos[Event[i].waiting]);//记录空的位置
        }else{//现在操作还
            //还哪一个，换到哪里，这里就要对三个数组改变
            int p=emptypos.top();
            emptypos.pop();//这就是优先队列的方法的性质了，top返回值，但是不能修改
            
            //拿到了还的位置,在key中做出修改
            key[p]=Event[i].waiting;
            //然后是pos的更新
            pos[Event[i].waiting]=p;
        }
    }
    //完了，遍历看看吧;
    // for(int i=1;i<=N;i++){
    //     cout<<key[i]<<" ";
    // }
    auto end=chrono::high_resolution_clock::now();
    double T=chrono::duration<double,ratio<1,1000>>(end-start).count();
    cout<<"\n";
    cout<<"时间："<<T<<"ms";


}