#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

bool circle90(int n,vector<string>&,vector<string>&);
bool circle180(int n,vector<string>&,vector<string>&);
bool circle270(int n,vector<string>&,vector<string>&);
bool levelmirror(int n,vector<string>&,vector<string>&);
bool combination(int n,vector<string>&,vector<string>&);
bool original(int n,vector<string>&,vector<string>&);

int main(){
    int n;
    cin>>n;
    vector<string> s1;
    vector<string> s2;
    string s;
    for(int i=0;i<n;i++){
        cin>>s;
        s1.push_back(s);
    }
    for(int i=0;i<n;i++){
        cin>>s;
        s2.push_back(s);
    }
    if(circle90(n,s1,s2)){cout<<1;}
    else if(circle180(n,s1,s2)){cout<<2;}
    else if(circle270(n,s1,s2))cout<<3;
    else if(levelmirror(n,s1,s2))cout<<4;
    else if(original(n,s1,s2))cout<<6;
    else if(combination(n,s1,s2))cout<<5;
    else cout<<7;
}

bool circle90(int n,vector<string>& s1,vector<string>& s2){
    bool result=true;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(s1[i][j]!=s2[j][n-1-i]){result=false;break;}
        }
    }
    return result;
}
bool circle180(int n,vector<string>& s1,vector<string>&s2){
    bool result=true;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(s1[i][j]!=s2[n-1-i][n-1-j]){result=false;break;}
        }
    }
    return result;
}

bool circle270(int n,vector<string>& s1,vector<string>& s2){
    bool result=true;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(s1[i][j]!=s2[n-1-j][i]){result=false;break;}
        }
    }
    return result;
}

bool levelmirror(int n,vector<string>& s1,vector<string>& s2){
    bool result=true;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(s1[i][j]!=s2[i][n-1-j]){result=false;break;}
        }
    }
    return result;
}

bool combination(int n,vector<string>& s1,vector<string>& s2){
    vector<string> v(n,string(n,' '));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            v[i][j]=s1[i][n-1-j];
        }
    }
    if(circle90(n,v,s2)||circle180(n,v,s2)||circle270(n,v,s2))return true;
    else return false;
}

bool original(int n,vector<string>& s1,vector<string>& s2){
    bool result=true;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(s1[i][j]!=s2[i][j]){result=false;break;}
        }
    }
    return result;
}

