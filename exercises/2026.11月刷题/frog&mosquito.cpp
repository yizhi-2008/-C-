#include <iostream>
#include <algorithm>
#include <vector>
#include <set>//multiset不存在
using namespace std;

struct Segtree{
    int n;
    vector<long long> remx;
    //默认构造函数
    Segtree(int n){build(n);}
    
    void build(int n1){
        n=n1;
        remx.assign(4*n+4,-1e18);//分配内存并初始化，初始值为一个极小值，为的是以后调用max是一定成功
    }

    void update(int index,int value,int node,int l,int r){ //这里r，l，node都是为了递归调用专门设置的值，实际上第一次调用的时候都是确认值
        if(l==r){
            remx[node]=value;
            return;//这里走到了最深的递归处，成功把下标为index的值找到并且改变其值
        }
        int mid=l+(r-l)/2;

        if(index<=mid){
            update(index,value,node*2,l,mid);
        }else{
            update(index,value,node*2+1,mid+1,r);
        }

        remx[node]=max(remx[node*2],remx[node*2+1]);//这段放在最后，让我更加深入理解了递归，当递归到最深处的时候，才逐步从最底层开始执行这些步骤，最后就完成了线段树的重建
    }
    //既然上边已经说了这个函数有些参数是恒参，这里就封装一下

    void update(int index,int value){
        update(index,value,1,0,n-1);
    }

    //你亲爱的，告诉我，我们的时间为什么一区不复返呢？
    //算了，接下来，我们要实现的是lower_bound算法，因为要明确了最左边的青蛙先吃，所以我们应该拼了命地在二分时从左边开始

    int findfirst(int target,int rb,int node,int l,int r){
        if(l>rb||remx[node]<target)return -1;
        if(l==r)return l;//跨越层层阻碍，终于抵达最深层的调用，这说明在这个单个元素的区间里面满足是最左侧的，并且满足大于target
        int mid=l+(r-l)/2;
        int result=findfirst(target,rb,node*2,l,mid);
        if(result!=-1)return result;
        return findfirst(target,rb,node*2+1,mid+1,r);
    }//看到这个递归了吗，这简直是登封造极的神作

    //不说了，封装
    int findfirst(int target,int rb){
        return findfirst(target,rb,1,0,n-1);
    }

    

};

struct frog{
        int id;
        int SUM=0;
        int pos;
        int length;

        bool operator<(const frog& b)const{
            return pos<b.pos;
        }
    };

    //天空黑到一定程度，就会熠熠生辉

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);


    int n,m;
    cin>>n>>m;

    vector<frog> Frog(n);

    for(int i=0;i<n;i++){
        cin>>Frog[i].pos>>Frog[i].length;
        Frog[i].id=i;
    }

    sort(Frog.begin(),Frog.end());//读取完了，也排序完了，这个时候你想做什么呢，没什么可做的时候就想象接下来我要开始吃蚊子了，诶！！！，我的舌头还没装呢

    //这场手术很成功，结束了我悲惨的一生
    //不知为何，dsh先把pos和，length取了出来，我想这些数据取出来的逻辑更清晰吧
    vector<int> frogpos(n);//记录青蛙的位置;
    vector<int> frogid(n);//记录了这只青蛙原本的序号
    vector<int> froglength(n);//记录了这只青蛙的舌头长度
    for(int i=0;i<n;i++){
        frogpos[i]=Frog[i].pos;
        frogid[i]=Frog[i].id;
        froglength[i]=Frog[i].length;
    }

    //天不生我龚铭浩，学道万古如长夜
    Segtree seg(n);//默认构造函数发力吧
    for(int i=0;i<n;i++){//你看其实我早就把值填好了，现在才告诉线段树
        seg.update(i,frogpos[i]+froglength[i]);
    }//最伟大的人还是败给了时间

    //大树已成，现在，蚊子降临
    //我先创建一个目前没有被吃掉的蚊子集合
    multiset<pair<int,int>> waiting;//等待死亡
    //multiset自己排好了序

    for(int i=0;i<m;i++){
        int x,m;
        cin>>x>>m;
        int rb=int(upper_bound(frogpos.begin(),frogpos.end(),x)-frogpos.begin()-1);//前半段在升序的有序数组中查到的第一个位置严格大于x的青蛙，前去begin（）才得到下标，在减一，obviously
        //得到第一个位置小于等于x的青蛙，firstfind的边界范围确定
        int j=seg.findfirst(x,rb);
        if(j==-1){
            waiting.emplace(x,m);
            continue;
        }

        Frog[j].length+=m;
        Frog[j].SUM++;
        int reach=Frog[j].length+Frog[j].pos;
        //舌头变长了呢，那就尝试能不能吃掉再waiting里面的蚊子吧
        //auto it=lower_bound(waiting.begin(),waiting.end(),{Frog[j].pos,-1e9});//set和map有自带的lower_bound
        auto it=waiting.lower_bound({Frog[j].pos,-1e9});
        while(it!=waiting.end()&&it->first<=reach){
            reach+=it->second;
            Frog[j].SUM++;
            Frog[j].length+=it->second;
            it=waiting.erase(it);
        }

        //我已经吃完了我能吃的了，现在更新一下线段树吧
        seg.update(j,reach);
    }
//蚊子处理完毕，输出
//弄一个数组，把sort后的映射一下
vector<frog>  helper(n);
for(int i=0;i<n;i++){
    helper[Frog[i].id]=Frog[i];
}

for(int i=0;i<n;i++){
    cout<<helper[i].SUM<<" "<<helper[i].length<<"\n";
}

    
}
