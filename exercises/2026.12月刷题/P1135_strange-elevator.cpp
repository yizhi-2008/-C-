#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int n,a,b;
vector<int> v;

int main(){
    cin>>n>>a>>b;
    if(a==b){
        cout<<0;
        return 0;
    }
    v.resize(n+1);
    for(int i=1;i<=n;i++){
        cin>>v[i];
    }
    vector<int> floor(n+1,-1);//这是路线数记录表
    floor[a]=0;

    //这道题是一种线性的移动，构成了一个二维网状
    //似乎还有永远无法到达的地方，怎么说明呢，到达自己楼层，就是0，所以把没有到达的楼层设置为-1好了
    //每一层楼有两种选择，但是要先判断是否合法，>=1，<=n
    //根据样例，开关的按钮是decoration

    //这道题应该使用bfs，因为是在求最少次数，dfs一定要所有路径都走一遍才能断言
    queue<int> q;
    q.push(a);
    //bfs从起点开始，一步步来，到达了直接输出，一定是最短路径了
    while(!q.empty()){
        int f=q.front();
        q.pop();
        int up=f+v[f];
        int down=f-v[f];
        if(up<=n){
            if(up==b){
                cout<<1+floor[f];
                return 0;
            }
            if(floor[up]==-1){
            q.push(up);
            floor[up]=1+floor[f];
            }
        }
        if(down>=1){
            if(down==b){
                cout<<1+floor[f];
                return 0;
            }
            if(floor[down]==-1){
            q.push(down);
            floor[down]=floor[f]+1;
            }
        }
    }

    cout<<-1;
}