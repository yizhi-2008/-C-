#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
using namespace std;

random_device seed;
seed_seq shuzi{seed(),seed(),seed(),seed()};
mt19937 gen(shuzi);
uniform_int_distribution<int> dist(1,1000);

int getrandom(){
    return dist(gen);
}

int main(){
    int x,y,z;
    cin>>x>>y>>z;

    vector<vector<vector<int>>> v(x,vector<vector<int>>(y,vector<int>(z)));
    for(int i=0;i<x;i++){
        for(int j=0;j<y;j++){
            for(int k=0;k<z;k++){
                v[i][j][k]=getrandom();
            }
        }
    }

    //三维数组构造完成，数据导入成功，接下来就是数数了，我有选择困难症，不如target也用random生成吧
    int target=getrandom();
    int count0=0;
    //下面是最基础的遍历
    for(int i=0;i<x;i++){
        for(int j=0;j<y;j++){
            for(int k=0;k<z;k++){
                if(v[i][j][k]==target){
                    count0++;
                }
            }
        }
    }
    
    //然后是用count来数，遍历也用for的另一种形式
    int count1=0;
    for(auto& x1:v){
        for(auto& y1:x1){
            count1+=count(y1.begin(),y1.end(),target);
        }
    }


    cout<<"count0="<<count0<<"\n"<<"count1="<<count1<<endl;
}