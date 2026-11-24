#include <iostream>
#include <algorithm>
using namespace std;

int main(){
    int j=0;
    int temp;
    int n,k,M,D;
    cin>>n>>k>>M>>D;
    for(int i=1;i<=M;i++){
            temp=n-n%i;//这里改为用临时变量储存，防止n不断减小
            if(n/i/k>D){
                j=max(j,i*D);
            }else{
                if(n/i%k==0)j=max(j,n/k);
                else{
                    j=max(j,(n/i/k+1)*i);
                }
            }
        }
    cout<<j;
}