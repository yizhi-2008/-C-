#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main(){
    string str1,str2;
    cin>>str1>>str2;
    int length1=(int)str1.size();
    int length2=(int)str2.size();
    int count1=0;
    if(length1==0||length2==0){cout<<max(length1,length2);return 0;}
    if(length1>length2){
        int n=length1-length2;
        str1.erase(0,n);
        count1+=n;
    }else if(length1<length2){
        int n=length2-length1;
        str2.erase(0,n);
        count1+=n;
    }
        while(!(str1.compare(str2)==0)&&!str1.empty()&&!str2.empty()){
            str1.erase(0,1);
            str2.erase(0,1);
            count1++;count1++;
        }
    cout<<count1;
}