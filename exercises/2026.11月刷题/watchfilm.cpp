#include <iostream>
#include <vector>
using namespace std;

struct films{
    int audio,caption;
};

int main(){
    int n,m;
    cin>>n;
    vector<int> language(1001);
    int a;
    for(int i=1;i<=n;i++){
        cin>>a;
        language[a]++;//边读边记录数量
    }

    cin>>m;
    vector<films> film(m);
    for(int i=0;i<m;i++){cin>>film[i].audio;}
    for(int i=0;i<m;i++){cin>>film[i].caption;}

    pair<int,int> best={-1,-1};
    for(int i=0;i<m;i++){
        pair<int,int> cur={language[film[i].audio],language[film[i].caption]};
        if(cur>best){best=cur;}
    }

    if(best.first==0&&best.second==0){cout<<"unsatisfied";return 0;}


    bool first=true;
    for(int i=0;i<m;i++){
        if(language[film[i].audio]==best.first&&language[film[i].caption]==best.second){
            if(!first)cout<<" ";
            first=false;
            cout<<i+1;
        }
    }    
}