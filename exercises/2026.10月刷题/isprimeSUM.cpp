#include <iostream>
using namespace std;

int main(){
    int count=0;
    int SUM=0;
    int l;
    cin>>l;
    bool continuation=true;
    for(int i=2;continuation;i++){
        bool isprime=true;
        for(int j=2;j<i/2+2;j++){//    这里i==2时根本就不会进入内层循环
            if(i==2){
                if(SUM+i>l){
                    continuation=false;
                    break;
                }else{
                    SUM+=i;
                    cout<<i<<"\n";
                    count++;
                }
            }else{
                if(i%j==0)isprime=false;
            }
            
        }
        if(isprime&&i!=2){
            if(SUM+i>l){continuation=false;break;}
            else{SUM+=i;cout<<i<<"\n";count++;}
        }
    }
    cout<<count;
}