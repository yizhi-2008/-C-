#include <iostream>
#include <string>
#include <cctype>
using namespace std;

void change(string& a){
    size_t pos=a.find('[');
    while(a.find('[',pos+1)!=string::npos){
        pos=a.find('[',pos+1);
    }//似乎只能实现从右往左的最内层
    size_t end=a.find(']',pos+1);
    size_t num=pos+1;
    while(isdigit(a[num+1])){
        num++;
    }//取出数字
    
    int n=stoi(a.substr(pos+1,num-pos+1));//取对了
    string rep=a.substr(num+1,end-num-1);//取对了
    for(int i=0;i<n-1;i++){
        a.insert(end+1,rep);
    }
    
    a.erase(end,1);
    a.erase(pos+1,num-pos);
    a.erase(pos,1);
    
    
    
}


int main(){
    string a;
    cin>>a;
    while(a.find('[')!=string::npos){
        change(a);
    }
    cout<<a;
    // string test="[[[]]]";
    // size_t pos=test.find('[');
    // size_t pos1=test.find('[',pos+1);
    // cout<<pos<<" "<<pos1;从起点pos+1(算上这个点)
}