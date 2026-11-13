#include <iostream>
#include <algorithm>
#include <vector>
#include <set>
using namespace std;

struct Segtree{
    //树的大小
    int n;
    vector<int> mx;//节点储存了每一段数据的最大值

    Segtree(int n){init(n);}
    void init(int n1){
        n=n1;
        mx.assign(4*n+4,1e-9);
    }//地基创建完毕

    //建树加更新
    void update(int index,int l,int r,int node,int value){//index是原数组改变的位置下标，l和r是这段数组的左右边界，value是改变后的值，用来更新节点的最大值，node是递归的
        //其实l，s，node在调用的时候就已经是确定的，这里导入作形参，纯粹是为了递归
        if(l==r){
            mx[node]=value;//递归到了最深处，这个时候其实l==r==node，这里只是为了体现出我是在更新树，用的节点
            return;
        }
        //要到达最深处，最好就是进行二分搜索，对index
        int mid=l+(r-l)/2;
        if(index<=mid){
            update(index,l,mid,2*node,value);
        }else{
            update(index,mid+1,r,2*node+1,value);
        }//看到这里其实也明白了这里应该要封装一下这个函数，导入实际会变的就两个值，五个形参不符合人们的使用惯性

        //其他节点的更新写在函数最后，无他，只是在递归到最深处后逐层往上回归的时候，用max取两个子节点的最大值，可以省去无数次遍历
        //你问我这里会不会越界，请移步至函数第一段，到了最深处不会执行该程序
        mx[node]=max(mx[node*2+1],mx[node*2]);
    }

    //封装，提高可读性和可用性
    void update(int index,int value){
        update(index,0,n-1,1,value);
    }

    //线段树之所以能够二分查找，正是这里
    //考虑到题目中左边的青蛙具有优先吃的权利，请拼命从左子树开始查吧
    int findfirst(int target,int rb,int l,int r,int node){//查找的区间是[0,rb];
        if(l>rb||mx[node]<target)return -1;//记住这个-1，后面很多特判需要
        if(l==r)return l;//跨越多层条件限制，到达最深处，别怀疑，这就是答案；
        int mid=l+(r-l)/2;
        int result=findfirst(target,rb,l,mid,2*node);
        if(result!=-1)return result;
        return findfirst(target,rb,mid+1,r,2*node+1);
    }

    int findfirst(int target,int rb){
        return findfirst(target,rb,0,n-1,1);
    }
};
struct frog{
    int id;
    int pos;
    int length;
    int SUM=0;

    bool operator<(const frog& b){
        return pos<b.pos;
    }
};

int main(){
    int n,m;
    cin>>n>>m;
    vector<frog> Frog(n);

    //初始化青蛙
    for(int i=0;i<n;i++){
        cin>>Frog[i].pos>>Frog[i].length;
        Frog[i].id=i;
    }

    sort(Frog.begin(),Frog.end());
//现在青蛙按位置升序排

    Segtree seg(n);
    for(int i=0;i<n;i++){
        seg.update(i,Frog[i].length+Frog[i].pos);
    }

    vector<int> pos(n);
    for(int i=0;i<n;i++){
        pos[i]=Frog[i].pos;
    }


    //吃蚊子
    multiset<pair<int,int>> waiting;
    int mx,mm;
    for(int i=0;i<m;i++){
        cin>>mx>>mm;
        int rb=int(upper_bound(pos.begin(),pos.end(),mx)-pos.begin()-1);//得到了后续搜的边界

        int j=seg.findfirst(mx,rb);
        if(j==-1){
            waiting.emplace(mx,mm);
            continue;//下一只蚊子
        }
            Frog[j].SUM++;
            Frog[j].length+=mm;
            int reach=Frog[j].pos+Frog[j].length;
            auto it=waiting.lower_bound({Frog[j].pos,1e-9});
            while(it!=waiting.end()&&it->first<=reach){
                Frog[j].length+=it->second;
                Frog[j].SUM++;
                reach+=it->second;
                it=waiting.erase(it);
        }
        seg.update(j,reach);
    }

    vector<frog> helper(n);
    for(int i=0;i<n;i++){
        helper[Frog[i].id]=Frog[i];
    }
    for(int i=0;i<n;i++){
        cout<<helper[i].SUM<<" "<<helper[i].length<<"\n";
    }

}
    
