#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

bool isright(char c,string right){
    return right.find(c)!=string::npos;
}
bool isleft(char c,string left){
    return left.find(c)!=string::npos;
}

int main(){
    unordered_set<string> st;
    int N;
    cin>>N;
    string left="qwertasdfgzxcvbQWERTASDFGZXCVB";
    string right="yuiophjklmnYUIOPHJKLMN"; 
    vector<string> ss(N);
    for(int i=0;i<N;i++){
        cin>>ss[i];
    }

    vector<int> times(N,2);
    for(int i=0;i<N;i++){
        bool Left = isleft(ss[i][0],left)? true:false;
        for(int j=1;j<(int)ss[i].size();j++){
        if(Left){
            if(isleft(ss[i][j],left))times[i]+=4;
            else {times[i]+=2;Left = false;}
        }
        else{
            if(isright(ss[i][j],right))times[i]+=4;
            else {times[i]+=2;Left=true;}
        }
    }
}
    for(int i=0;i<N;i++){
        if(st.count(ss[i])){
            times[i]/=2;
        }else{
            st.insert(ss[i]);
        }
    }
    int SUM=0;
    for(int i=0;i<N;i++){
        SUM+=times[i];
    }
cout<<SUM;
}