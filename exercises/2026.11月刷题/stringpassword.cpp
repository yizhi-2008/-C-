#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

int main(){
    vector<string> str={
        " zero "," one "," two "," three "," four "," five "," six "," seven "," eight "," nine "," ten "," eleven "," tewlve "," thirteen "," fourteen "," fifteen "," sixteen "," seventeen"," eighteen "," nineteen "," twenty "
        };
    vector<string> str1={" a "," both "," another "," first "," second "," third "};
    string s;
    getline(cin,s);//读取数字
    s.erase(s.end()-1);
    s=" "+s+" ";
    transform(s.begin(),s.end(),s.begin(),[&](unsigned char c){return tolower(c);});
    vector<int> v;
    for(int i=0;i<=20;i++){
        size_t p=s.find(str[i]);
        while(p!=string::npos){
            v.push_back(i);
            p=s.find(str[i],p+1);
        }
    }
    for(int i=0;i<6;i++){
        if(i==0||i==2||i==3){
            size_t p=s.find(str1[i]);
            while(p!=string::npos){
                v.push_back(1);
                p=s.find(str1[i],p+1);
            }
        }
        else if(i==1||i==4){
            size_t p =s.find(str1[i]);
            while(p!=string::npos){
                v.push_back(2);
                p=s.find(str1[i],p+1);
            }
        }else{
            size_t p=s.find(str1[5]);
            while(p!=string::npos){
                v.push_back(3);
                p=s.find(str1[i],p+1);
            }
        }
    }

    for(int i=0;i<(int)v.size();i++){
        v[i]=v[i]*v[i];
        v[i]%=100;
    }

    sort(v.begin(),v.end());
    string password="";
    for(int i=0;i<(int)v.size();i++){
         string help=to_string(v[i]);
        if(help.size()==1){help="0"+help;}
        password+=help;
    }
    auto it=password.begin();
    while(password.size()>1&&*it=='0'){
        it=password.erase(it);
    }
    if(password.empty())cout<<0;
    else cout<<password;
}