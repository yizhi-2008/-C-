#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int n;
    cin>>n;
    if(n<=2){cout<<"yes";return 0;}
    bool determination=false;
    vector<int> v(n);
    for(int i=0;i<n;i++){
        cin>>v[i];
    }

int j=0;
for(int i=0;i<n-1;i++){
    if(v[i]==v[i+1])j++;
    else break;
}




    int firstnode=j;
    if(v[j]>=v[j+1]){
        for(int i=j;i<n-1;i++){
            if(v[i]>v[i+1])firstnode++;
            else {break;}
        }
        if(firstnode==n-1){
            cout<<"Yes";
            return 0;
        }
        
        if(v[firstnode]>v[firstnode+1]){
        for(int i=firstnode;i<n-1;i++){
            if(v[i]>v[i+1]){
                continue;
            }
            else{
                determination=true;
                break;
            }
        }
    }else if(v[firstnode]<v[firstnode+1]){
        for(int i=firstnode;i<n-1;i++){
            if(v[i]<v[i+1]){
                continue;
            }
            else{
                determination=true;
                break;
            }
        }
    }else{determination = true;}
    }
    else if(v[j]<=v[j+1]){
        for(int i=j;i<n;i++){
            if(v[i]<v[i+1])firstnode++;
            else {break;}
        }
         if(firstnode==n-1){
            cout<<"Yes";
            return 0;
        }
        if(v[firstnode]>v[firstnode+1]){
        for(int i=firstnode;i<n-1;i++){
            if(v[i]>v[i+1]){
                continue;
            }
            else{
                determination=true;
                break;
            }
        }
    }else if(v[firstnode]<v[firstnode+1]){
        for(int i=firstnode;i<n-1;i++){
            if(v[i]<v[i+1]){
                continue;
            }
            else{
                determination=true;
                break;
            }
        }
    }else{determination = true;}
    }
    
    if(determination){
        cout<<"No";
    }else{
        cout<<"Yes";
    }
}