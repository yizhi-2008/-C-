#include <iostream>

using namespace std;

int main(){
    int T,n;
    cin>>T;
    int a[10000];
    
    for(int i=0;i<T;i++){
        bool result=true;
        cin>>n;
        for(int j=0;j<n;j++){
            cin>>a[j];
        } for(int i=0;i<n-1;i++){
                if(a[i]==a[i+1]){
                    result=false;
                    break;
                }
            }
        if(a[0]>a[1]){
            bool Switch=true;
              
            for(int k=1;k<n-1;k++){
                if(Switch){
                    if(a[k]<a[k+1]){
                        Switch=false;
                        continue;
                    }else {result=false;break;}
                }
                if(!Switch){
                    if(a[k]>a[k+1]){
                        Switch=true;
                        continue;
                    }else {result = false; break;}
                }
        }
    }
   else if(a[0]<a[1]){
            bool Switch=true;
            for(int i=0;i<n-1;i++){
                if(a[i]==a[i+1]){
                    result=false;
                    break;
                }
            }
            for(int k=1;k<n-1;k++){
                if(Switch){
                    if(a[k]>a[k+1]){
                        Switch=false;
                        continue;
                    }else {result=false;break;}
                }
                if(!Switch){
                    if(a[k]<a[k+1]){
                        Switch=true;
                        continue;
                    }else {result = false; break;}
                }
        }
    }
    if(result){cout<<"Yes"<<endl;;}else{cout<<"No"<<endl;}
}
}