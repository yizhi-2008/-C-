#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

   //先用筛法把素数选出来
    vector<bool> nprime(100000000);//true的时候是合数


int count1=0;
void filter(vector<int> v,int k,int sum,int n,int j){//n记录的是v还剩下的大小,k也能反应出还要加多少次,j是不变量就是v的大小
    //加不加，条件选择
    if(k==0){
        if(!nprime[sum])count1++;
        return;
    }
    if(k<n){//剩下的还够加这么多
        filter(v,k,sum,n-1,j);
        filter(v,k-1,sum+v[j-n],n-1,j);
    }
    else{
        filter(v,k-1,sum+v[j-n],n-1,j);
    }
    
}

int main(){
    int n,k;
    cin>>n>>k;
    for(int i=2;i*i<100000000;i++){
        if(!nprime[i]){
            for(int j=i*i;j<100000000;j+=i){
                nprime[j]=true;
            }
        }
    }
 

    vector<int> v(n);
    for(int i=0;i<n;i++){
        cin>>v[i];
    }
  //  cout<<v[0];
    filter(v,k,0,n,n);
    cout<<count1;
   // int count;
}