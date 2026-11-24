#include <iostream>
#include <string>
using namespace std;

int main(){
    string a;
    cin>>a;
    int countb=0,countg=0;
    for(int i=0;i<(int)a.size();i++){
        if(a[i]=='b')countb++;
        if(a[i]=='o'&&i>=1&&a[i-1]!='b')countb++;
        if(a[i]=='y'&&a[i-1]!='o')countb++;
        if(a[i]=='g')countg++;
        if(a[i]=='i'&&a[i-1]!='g')countg++;
        if(a[i]=='r'&&a[i-1]!='i')countg++;
        if(a[i]=='l'&&a[i-1]!='r')countg++;
    }
    cout<<countb<<"\n"<<countg;
}