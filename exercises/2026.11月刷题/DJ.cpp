#include <iostream>
#include <string>
#include <vector>
using namespace std;


int main(){
    vector<string> ss;
    string str;
    cin>>str;
    string target="WUB";
    bool consistency=true;
    size_t end=0,start=0;
    while(str.find(target,start)!=string::npos){
        start=str.find(target,start);
        end=start+3;
        while(end+3<=str.size()&&str.compare(end,3,target)==0){
            end=end+3;
        }
        str.replace(start,end-start,1,' ');//同样为字替换符
    }
    string ws=" \t\n\r\f\v";
    size_t t=str.find_first_not_of(ws);
    str.erase(0,t);
    cout<<str;
}