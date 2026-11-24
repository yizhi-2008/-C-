#include <iostream>
#include <vector>
using namespace std;

int main(){
    int n,k;
    cin>>n>>k;
    vector<int> v;
    int y;
    for(int i=0;i<n;i++){
        cin>>y;
        v.push_back(y);
    }
    vector<vector<int>> v1(k,vector<int>(2));//(size,initialvariable)
    for(int i=0;i<k;i++){
        for(int j=0;j<2;j++){
            cin>>v1[i][j];
        }
    }

    vector<int> monkey(n+1);
    // vector<int> ranking(n+1);
    for(int i=1;i<n+1;i++){
        for(int j=i;j<n;j++){
            if(v[i-1]>v[j])monkey[i]++;
            else if(v[i-1]<v[j])monkey[j+1]++;//名次排序的错误
        }
    }


    for(int i=0;i<k;i++){
            if(v[v1[i][0]-1]>v[v1[i][1]-1])                                      //这里没有考虑本来就不能作instructor的情况
            monkey[v1[i][0]]--;
            else if(v[v1[i][0]-1]<v[v1[i][1]-1])
            monkey[v1[i][1]]--;
    }

    for(int i=1;i<n+1;i++){
        if(monkey[i]>0)cout<<monkey[i]<<" ";
        else cout<<0<<" ";
    }
}