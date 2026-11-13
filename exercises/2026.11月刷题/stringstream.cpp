#include <iostream>
#include <algorithm>
#include <string>
#include <sstream>
using namespace std;

int main(){
    int n;
    cin>>n;
    cin.ignore(10000,'\n');

    string aa;
    char ope;
    for(int i=0;i<n;i++){
        getline(cin,aa);
        stringstream ss(aa);
        string t1,t2,t3;
        int a,b;
        ss>>t1>>t2;
        if(ss>>t3){
            ope=t1[0];
            a=stoi(t2);
            b=stoi(t3);
        }else{
            a=stoi(t1);
            b=stoi(t2);
        }

        if(ope=='a'){
            cout<<a<<"+"<<b<<"="<<a+b<<"\n";
            cout<<(to_string(a)+to_string(b)+to_string(a+b)).size()+2<<"\n";
        }else if(ope=='b'){
            cout<<a<<"-"<<b<<"="<<a-b<<"\n";
            cout<<(to_string(a)+to_string(b)+to_string(a-b)).size()+2<<"\n";
        } else{
            cout<<a<<"*"<<b<<"="<<a*b<<"\n";
            cout<<(to_string(a)+to_string(b)+to_string(a*b)).size()+2<<"\n";
        }
    }
}