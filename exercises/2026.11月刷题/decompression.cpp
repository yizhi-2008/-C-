#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(){
    string a;
    cin>>a;
    int N=a.size();
    cout<<N<<" ";
    char target='0';
    int count=0;
    auto process=[&](char c){
        if(c==target){
            count++;
        }else{
            target=target=='0'? '1':'0';
            cout<<count<<" ";
            count=1;
        }
    };
    for(int i=0;i<N;i++){
        process(a[i]);
    }
    char c;
    while(cin>>c){
        process(c);
    }
    cout<<count;
}