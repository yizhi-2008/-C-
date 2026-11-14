#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

int main(){
    string a,b;
    cin>>b;
    cin.ignore(10000,'\n');
    getline(cin,a);
    a=" "+a+" ";
    b=" "+b+" ";
    transform(a.begin(),a.end(),a.begin(),[&](unsigned char c){return tolower(c);});
    transform(b.begin(),b.end(),b.begin(),[&](unsigned char c){return tolower(c);});
    int count=0;
    size_t p=a.find(b);
    size_t t=p;
    while(p!=string::npos){
        count++;
        p=a.find(b,p+1);
    }
    if(count>0){
        cout<<count<<" "<<t;
    }else{
        cout<<-1;
    }
}