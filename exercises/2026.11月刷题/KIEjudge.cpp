#include <iostream>
#include <vector>
using namespace std;

struct employer{
    int E,I,K;


    bool operator<(const employer& b){
        return (E<b.E&&I<b.I&&K<b.K);
    }
};

int main(){
    int N;
    cin>>N;
    vector<employer> v(N);
    for(int i=0;i<N;i++){
        cin>>v[i].K;
    }
    for(int i=0;i<N;i++){
        cin>>v[i].I;
    }
    for(int i=0;i<N;i++){
        cin>>v[i].E;
    }

    int count1=0;
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            if(v[i]<v[j]){count1++;break;}
        }
    }
    cout<<count1;
}