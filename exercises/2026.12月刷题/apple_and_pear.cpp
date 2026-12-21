#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n;
//i与bi很好组织，v[i]取出其限制，然后把bool数组的对应编号改为……不对，一个果子会有多个限制，这就需要一个二维数组来储存限制一个果子的所以果子

vector<vector<int>> group;//这是这一个，而且每一个一维数组一定是顺序排列的，说明还是要一个普通数组来表示i限制的bi
//vector<int> restri;//这下好了
//而且当果子的编号过去了，还是没有被限制，那么它就是不被限制之人
//两种果子自由搭配，所以要两个数组来储存这些果子
vector<int> addapple,addpear;//储存的是编号了啦
vector<int> fruit;
vector<int> up;

struct choose{
    int value;
    int ma;
    int a;
    int p;

    bool operator>(const choose& b){
        if(value!=b.value)return value>b.value;
        if(ma!=b.ma)return ma>b.ma;
        if(a!=b.a)return a>b.a;
        return p>b.p;
    }//记住了，我们要用大于号做比较，且是一定严格大于，不会出现等于的情况，不是大于，else就是小于
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    fruit.resize(2*n+1);group.resize(2*n+1);up.resize(2*n+1);
    for(int i=1;i<=2*n;i++){
        cin>>fruit[i];
    }
    for(int i=1;i<=2*n;i++){
        cin>>up[i];
        group[up[i]].push_back(i);//把我的爸爸们放进去
    }
    for(int i=1;i<=2*n;i++){
        if(group[i].empty()){
            if(i>=1&&i<=n)addapple.push_back(i);
            if(i>=n+1)addpear.push_back(i);
        }
    }

    //现在开始搜索
    vector<int> ans;
    for(int i=0;i<n;i++){//注意到我的数组储存的大多是编号，这就很好处理了
        choose best{-1,-1,-1,-1};
        for(int x:addapple){
            for(int y:addpear){
                choose can{fruit[x]^fruit[y],fruit[x],x,y};
                if(can>best){
                    best=can;
                }
            }
        }

        ans.push_back(best.value);
        addapple.erase(find(addapple.begin(),addapple.end(),best.a));
        addpear.erase(find(addpear.begin(),addpear.end(),best.p));
        if(up[best.a]!=0)group[up[best.a]].pop_back();
        if(up[best.p]!=0)group[up[best.p]].pop_back();
        if(up[best.a]!=0)if(group[up[best.a]].empty())addapple.push_back(up[best.a]);
        if(up[best.p]!=0)if(group[up[best.p]].empty())addpear.push_back(up[best.p]);
    }

    for(auto x:ans){
        cout<<x<<" ";
    }

}