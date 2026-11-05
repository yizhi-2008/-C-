#include <iostream>
#include <string>
using namespace std;

int main(){
    string str;
    cin>>str;
    string target="WUB";
    size_t start=0;
    size_t end=0;
    while(start<str.size()){
        if(str.compare(start,3,target)==0){
            start+=3;
        }else{
            end=start;
            while(end<str.size()&&!(end+3<=str.size()&&str.compare(end,3,target)==0)){//这里要用<=号，因为compare是从当前下标开始往后数三个，也包括本身
                end++;
            }
            cout.write(str.data()+start,end-start);
            cout<<" ";
            start=end;
        }
    }
}