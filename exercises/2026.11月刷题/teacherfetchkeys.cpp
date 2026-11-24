#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Segtree{
    int n;//建树的大小
    vector<int> mx;//记录树的每一个节点的对应区间的最大值

    Segtree(int n){init(n);}//默认构造函数

    void init(int n1){
        n=n1;
        mx.assign(4*n+4,0);
    }

    void update(int index,int value,int node,int l,int r){//index对应更改的下标，value是改后的值，node是节点，
        if(l==r){//这里l==r==node
            mx[node]=value;
            return;
        }

        int mid=l+(r-l)/2;
        if(index<=mid){
            update(index,value,2*node,l,mid);
        }else{
            update(index,value,2*node+1,mid+1,r);
        }

        mx[node]=max(mx[node*2],mx[node*2+1]);//放在函数最后，递归到最深处才会在回归的时候执行，就是从树的底部向上执行

    }

    //封装函数
    void update(int index,int value){
        update(index,value,1,1,n);
    }

    int findfirst(int target,int rb,int node,int l,int r){//target是要找的小于等于的（这里是等于)
        //拼命从左边开始搜吧，毕竟题目要求左边空箱子优先
        if(l>rb||mx[node]<target)return -1;
        if(l==r)return l;
        int mid=l+(r-l)/2;

        int result=findfirst(target,rb,2*node,l,mid);
        if(result!=-1)return result;
        return findfirst(target,rb,2*node+1,mid+1,r);
    }

    //封装
    int findfirst(int target,int rb){
        return findfirst(target,rb,1,1,n);
    }

};

struct event{
    int time;
    int number;//物品的编号
    bool fetch;
    int pos;//要处理的物品在哪一个箱子里面


    bool operator<(const event& b){
        if(time!=b.time)return time<b.time;
        if(fetch!=b.fetch)return b.fetch;
        return number<b.number;
    }
};

int main(){
    int N,K;
    cin>>N>>K;
    
    vector<bool> empty(N+1);
    vector<int> number(N+1);
    vector<int> pos(N+1);//箱子和编号记录
    for(int i=1;i<=N;i++){
        number[i]=i;
        pos[i]=i;
    }
    Segtree seg(N);

    int a,b,c;
    int k=0;
    vector<event> Event(2*K);
    for(int i=0;i<K;i++){
        cin>>a>>b>>c;
        Event[k].time=b;
        Event[k].number=a;
        Event[k++].fetch=true;
        Event[k].time=b+c;
        Event[k].number=a;
        Event[k++].fetch=false;
    }

    sort(Event.begin(),Event.end());


    vector<int> emptybox;//记录空箱子
    for(int i=0;i<2*K;i++){
        if(Event[i].fetch){//拿东西
            emptybox.push_back(pos[Event[i].number]);
            empty[pos[Event[i].number]]=true;
            seg.update(pos[Event[i].number],1);
        }else{//还东西
            // if(empty[Event[i].number]){
            //     empty[Event[i].number]=false;
            //     seg.update(Event[i].number,0);
            //     pos[Event[i].number]=Event[i].number;
            //}
        
                int j=seg.findfirst(1,N);
                empty[j]=false;
                seg.update(j,0);
                pos[Event[i].number]=j;
            
        }
    }

    vector<int> helper(N+1);

for(int i=1;i<=N;i++){
    helper[pos[i]]=i;
}
for(int i=1;i<=N;i++){
   cout<<helper[i]<<" ";
}
    


}