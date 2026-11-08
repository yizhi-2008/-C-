#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct competitor{
    string name;
    int mark[7];
    int SUM=0;
};


int main(){
    int T;
    cin>>T;
    vector<competitor> v(T);
    for(int i=0;i<T;i++){
        cin>>v[i].name;
        for(int j=0;j<7;j++){
            cin>>v[i].mark[j];
        }
            sort(v[i].mark,v[i].mark+7);
            for(int k=1;k<6;k++){
                v[i].SUM+=v[i].mark[k];
            }
        }
    for(int i=0;i<T;i++){
        for(int j=0;j<T-i-1;j++){
            if(v[j].SUM<v[j+1].SUM){
                swap(v[j],v[j+1]);
            }
        }
    }
    for(int i=0;i<T;i++){
        cout<<v[i].name<<" ";
        cout<<v[i].SUM<<" ";
        cout<<"\n";
    }
}