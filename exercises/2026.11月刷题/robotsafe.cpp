#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int N;
    cin>>N;
    vector<string> ss(N);
    for(int i=0;i<N;i++){
        cin>>ss[i];
    }

    for(int i=0;i<N;i++){
        bool safe = true;
        int max_r=-10000;
        int min_l=0;
        for(int j=0;j<(int)ss[i].size();j++){
            if(isdigit(static_cast<unsigned char>(ss[i][j]))){
                int distance=ss[i][j]-'0';
                if(j-distance>max_r){max_r=j+distance;}
                else{safe=false;break;}
            }
        }
        string s=safe? "safe":"unsafe";
        cout<<s<<"\n";
    }
}