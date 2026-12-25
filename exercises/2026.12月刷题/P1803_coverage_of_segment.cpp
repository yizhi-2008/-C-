#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n;
vector<pair<int,int>> com;
vector<int> Time(1000002);

int main(){
    cin>>n;
    com.resize(n);
    for(int i=0;i<n;i++){
        int start,end;
        cin>>start>>end;
        com[i]={start,end};
    }

    sort(com.begin(),com.end(),[](auto com1,auto com2){
        if(com1.first!=com2.first)return com1.first<com2.first;
        return com1.second<com2.second;
    });//起点先排，如果有冲突，那么就取那一个终点最小的
    // //这个时候只需要记录当前的终点就行
    // for(auto p:com){
    //     cout<<p.first<<" "<<p.second<<"\n";
    // }
    int SUM=0;
    int e=com[0].second;
    for(int i=1;i<n;i++){
        int s=com[i].first;//取出下一个区间的起点
        if(s>=e){
            SUM++;
            e=com[i].second;
        }else{
            e=(e>=com[i].second? com[i].second:e);
        }
    }
    cout<<SUM+1;
}