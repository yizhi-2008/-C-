#include <iostream>
#include <cctype>
#include <string>
#include <algorithm>
#include <vector>
using namespace std;

vector<string> s; //储存满足条件的最长的所有string
int count1=0;
bool isvalid();
int Count(const string&,size_t);

int main(){
    string str;
    cin>>str;
    size_t a=0;
    Count(str,a);
    int right=0,left=0;
    int n=(int)s.size();
    for(int i=0;i<n;i++){
        int llength=0;
        int rlength=0;
        int a=(int)s[i].find("@");
        int b=(int)s[i].find(".");
        int Size =(int) s[i].size();
        llength=a;
        for(int j=0;j<a;j++){
            if(s[i][j]=='-'||isdigit(s[i][j]))llength--;
            else break;
        }
        rlength=Size-b;
        count1+=rlength*llength;
    }
cout<<count1;

}


bool isvalid(const char c){
    return isalnum(c)||c=='_';
}

int Count(const string& str,size_t l){//size_t l储存了左边界边界,应该是上一个"."所在
    size_t a=str.find("@",l);
    size_t b=str.find(".",a);
    string ss="@";
    for(size_t i=a+1;i<b;i++){
        if(str[i]=='@')return Count(str,b);
    }
    for(size_t i=a+1;i<b;i++){
        if(isalnum(str[i]))continue;
        else{return Count(str,b);}
    }

    size_t left=a-1;
    size_t right=b+1;
    while(left>l){
        if(isvalid(str[left])){ss=str[left]+ss;left--;}
    }
    while(isalpha(str[right])){ss=ss+str[right];right++;}
    s.push_back(ss);
    Count(str,b);
}