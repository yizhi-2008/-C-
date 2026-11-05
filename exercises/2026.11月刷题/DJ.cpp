#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main(){
    string str;
    cin>>str;
    size_t start=0;
    string target="WUB";
    string ss="";
    bool first = true;
    while(start<str.size()){
        if(str.compare(start,3,target)==0){
            start+=3;
        }else{
            if(!first)ss=ss+" ";
            first=false;
            while(start<str.size()&&!(start+3<=str.size()&&(str.compare(start,3,target)==0))){
                ss=ss+str[start];
                start++;
            }
        }
    }
    cout<<ss;
}